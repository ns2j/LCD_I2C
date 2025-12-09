#include "ShiftLCD.h"

#include "Wire.h"

/*
 * received data = address << 1 | Co | content ...
 *     |
 *     v
 * data buffer = adress << 1 | Co | num_data | content ...    
 */


#define I2C_SLAVE_ADDRESS 0x21 // the 7-bit address (remember to change this when adapting this example)

#define HEADER_SIZE 2  //address + co
#define DATA_HEADER_SIZE (HEADER_SIZE + 1) // +num_data
#define DATA_MAX_CONTENT_SIZE 60
#define DATA_BUFFER_SIZE (DATA_HEADER_SIZE + DATA_MAX_CONTENT_SIZE)

#define CO B10000000
#define RS B01000000

#define SEARCH_ADDR 1
#define SEARCH_CO 2
#define GET_NUM_DATA 3
#define GET_DATA 4

#define ILLEGAL_MODE 0
#define CMD_MODE 1
#define CHAR_MODE 2


ShiftLCD lcd(1, 3, 4);

byte data[DATA_BUFFER_SIZE];
int8_t index = 0;
int8_t done_index = 0;


inline uint8_t step(int8_t idx) {
  idx++;
  if (idx == DATA_BUFFER_SIZE)
    idx = 0;
  return idx; 
}

inline uint8_t get_empty_size() {
  uint8_t diff = index - done_index;
  if (diff == 0) return DATA_BUFFER_SIZE;
  if (diff > 0) return DATA_BUFFER_SIZE - diff;
  return -diff;
}

void receiveEvent(uint8_t howMany)
{
  //lcd.write('a');
  //lcd.print(howMany);
  uint8_t empty_size = get_empty_size();
  if (empty_size < DATA_HEADER_SIZE + 1) { //at least one content
    lcd.print("buffer full");
    return;
  }

  if (howMany < HEADER_SIZE + 1) {  //at least one content
    lcd.print("short data");
    return;
  } 
  
  if(Wire.available()) { //ADDR
    data[index]  = Wire.read();
    index = step(index);
  } else {
    lcd.print("addr missing");
  }
  if (Wire.available()) { //Co
    data[index] = Wire.read();
    index = step(index);
  } else {
    lcd.print("Co missing");
  }
  uint8_t content_size = howMany - HEADER_SIZE;
  uint8_t max_content_size = empty_size - DATA_HEADER_SIZE;
  uint8_t num_data = content_size < max_content_size ? content_size : max_content_size;
  data[index] = num_data;
  index = step(index);
  for (uint8_t i = 0; i < content_size; i++) {
    if (Wire.available()) {
      if (i < num_data) {
        data[index] = Wire.read();
        index = step(index);
      } else {
        Wire.read();
       // lcd.print("+");
      }
    } else {
      lcd.print("data missing");
    }
  }
}

void setup() {
  lcd.begin(16, 2);
  Wire.begin(I2C_SLAVE_ADDRESS);
  Wire.onReceive(receiveEvent);
}


void loop() {
  uint8_t state = SEARCH_ADDR;
  uint8_t mode = ILLEGAL_MODE;
  uint8_t num_data;
  
  while(done_index != index) {
    byte d = data[done_index];
    done_index = step(done_index);
      
    switch(state) {
    case SEARCH_ADDR:
      if ((d >> 1) == I2C_SLAVE_ADDRESS) state = SEARCH_CO;
      break;
    case SEARCH_CO:
      if (d & 0b00111111) {
        state = SEARCH_ADDR;
        break;
      }
 //     lcd.print(d, 2);
      if (d & RS) {
        mode = CHAR_MODE;
        state = GET_NUM_DATA;
      } else {
        mode = CMD_MODE;
        state = GET_NUM_DATA;
      }
      break;
    case GET_NUM_DATA:
      num_data = d;
      state = GET_DATA;
      break;
    case GET_DATA:
      if (mode == CMD_MODE) {
        lcd.command(d);
      } else if (mode == CHAR_MODE) {
        lcd.write(d);
      }
      num_data--;
      if (!num_data)
        state = SEARCH_ADDR;
      break;
    default:  
      lcd.print("-");
    }
  }  
}
