#include "LCD_I2C.h"         

LCD_I2C lcd(0x21,16,2);  // set address & 16 chars / 2 lines

void setup()
{
  lcd.init();                           // initialize the lcd 
}

void loop()
{ 
// digitalWrite(1, HIGH);
  lcd.autoscroll();
  lcd.setCursor(2, 0);
  //lcd.home();
  //lcd.rightToLeft();
  
  lcd.print("Hello World!");
  lcd.setCursor(0,1);
  lcd.print("Very very very long long long string");
  lcd.setCursor(0, 0);
  lcd.cursor();
  lcd.blink();

  delay(3000);
}
