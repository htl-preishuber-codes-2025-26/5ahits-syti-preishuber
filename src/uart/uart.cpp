#include "uart/uart.h"
#include <avr/io.h>
#include <util/delay.h>
#include "LiquidCrystalDisplay.h"

namespace uart {

  void init()
  {
    /*
    LCD::display.init();
    LCD::display.setBacklight(50);
    LCD::display.setCursor(0,0);
    LCD::display.clear();
    LCD::display.print("Test");
    */
    DDRF = 0xFF;
    //Baud Rate
    unsigned int ubrr = 103;
    UBRR0H = (unsigned char)(ubrr>>8);
    UBRR0L = (unsigned char)ubrr;
    /* Enable receiver and transmitter */
    UCSR0B = (1<<RXEN0)|(1<<TXEN0);
    /* Set frame format: 8data, 2stop bit */
    UCSR0C = (1<<USBS0)|(3<<UCSZ00);

    PORTF = 0xFF;
    _delay_ms(500);
    PORTF = 0x00;
    _delay_ms(500);
  }

  void send(uint8_t data)
  {
    PORTF = 0x0F;
    _delay_ms(500);
    PORTF = 0x00;
    _delay_ms(500);

    /* Wait for empty transmit buffer */
    while ( !( UCSR0A & (1<<UDRE0)) )
    ;
    /* Put data into buffer, sends the data */
    UDR0 = data;

    
    PORTF = 0xFF;
    _delay_ms(500);
    PORTF = 0x00;
  }

  uint8_t receive()
  {
    // TODO: Implement
  }
}