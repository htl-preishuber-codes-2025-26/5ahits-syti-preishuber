#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>

#include "spi/master.h"

int main()
{
  spi::master::init();
  spi::master::run();
  return 0;
}
