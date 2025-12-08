# Digispark LCD I2C Slave Program and Master Library   
## Slave Circuit
This circuit is one removed backlight on/off circuit from https://www.instructables.com/ATTiny4585-LCD-display-control-with-a-shift-regis/.   
Look salve program for pin assign. 
## Slave Program
Slave program is LCD_I2CSlave/LCD_I2CSlave.ino.
It depends on [ShiftLCD_Fixed](https://github.com/Chris--A/ShiftLCD_Fixed).   
## Master Library
Master library is LCD_I2C. It depends on ATTinyCore's Wire.h.
## Master and Slave Comunication Protocol
Master and slave comunication protocol is same as [ST7032i](https://akizukidenshi.com/goodsaffix/st7032.pdf).   
