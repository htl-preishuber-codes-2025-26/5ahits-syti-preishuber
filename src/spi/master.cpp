#include "spi/master.h"

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

namespace spi::master
{
  void init()
  {
    DDRF = 0xFF;
    DDRK = 0x00;

    DDRB |=  (1 << PB0); // Slave select
    DDRB |=  (1 << PB1); // Serial clock
    DDRB |=  (1 << PB2); // MOSI
    DDRB &= ~(1 << PB3); // MISO

    PORTB |= (1 << PB0);

    SPCR = 0x00;
    SPCR |=  (1 << SPE);  // Enable
    //SPCR |=  (1 << DORD); // Data order (LSB first)
    SPCR |=  (1 << MSTR); // Set Master
    SPCR |=  (1 << CPOL);
    SPCR &= ~(1 << CPHA);
    SPCR &= ~(1 << SPR1);
    SPCR |=  (1 << SPR0);

    SPSR &= ~(1 << SPI2X);
  }

  ISR(SPI_STC_vect)
  {
    // Interrupt Service Routine for SPI Serial Transfer Complete
  }
  void run()
  {
    while(1)
    {
      SPDR = 0xAA;
      while(!(SPSR & (1 << SPIF)));
      (void)SPDR;

      _delay_ms(10);
    }

  }
}