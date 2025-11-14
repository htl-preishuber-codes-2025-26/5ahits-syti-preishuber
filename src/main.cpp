#include "uart/uart.h"
#include <stdint.h>
#include <util/delay.h>
#include "LiquidCrystalDisplay.h"

/*
void setup()
{
  LCD::display.init();
  LCD::display.setBacklight(50);
  LCD::display.setCursor(0,0);
  LCD::display.clear();
  LCD::display.print("Test");
}*/
int main()
{
  uart::init();
  //LCD::display.print("Initated");
  while(1)
  {
    // examples:
    //LCD::display.clear();
    //LCD::display.print("Sending");
    uart::send('H');
    uart::send('o');
    uart::send('g');
    uart::send(' ');
    uart::send('R');
    uart::send('i');
    uart::send('d');
    uart::send('e');
    uart::send('r');
    uart::send('#');
    //LCD::display.clear();
    //LCD::display.print("Printed");
    // uint8_t data = uart::receive();
    _delay_ms(200);
  }
  return 0;
}
