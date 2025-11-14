#include <Arduino.h>
#include "LiquidCrystalDisplay.h"

unsigned char USART_Receive( void )
{
/* Wait for data to be received */
while ( !(UCSR0A & (1<<RXC0)) )
;
/* Get and return received data from buffer */
return UDR0;
}

 void setup()
  {
    //Baud Rate
    unsigned int ubrr = 103;
    UBRR0H = (unsigned char)(ubrr>>8);
    UBRR0L = (unsigned char)ubrr;
    /* Enable receiver and transmitter */
    UCSR0B = (1<<RXEN0)|(1<<TXEN0);
    /* Set frame format: 8data, 2stop bit */
    UCSR0C = (1<<USBS0)|(3<<UCSZ00);

    LCD::display.init();
    LCD::display.setBacklight(50);
    LCD::display.setCursor(0,0);
    //LCD::display.print("Input Ready!"); 
  }


void loop()
{
//LCD::display.clear();
unsigned char data = USART_Receive();
String trasmittedchar = String((char)data);
if(trasmittedchar == "#") {
    LCD::display.clear();
} else {
    LCD::display.print(trasmittedchar);
}

}