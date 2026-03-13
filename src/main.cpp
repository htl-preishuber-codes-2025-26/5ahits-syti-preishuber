#include <Arduino.h>
#include <util/delay.h>
#include <stdint.h>
#include "i2c/scanner.h"

void setup()
{
  Serial.begin(115200);
  i2c::init(100*1000);
}

void loop()
{
  uint8_t found = 0;
  Serial.println("Scanning ...");

  for (uint8_t addr = 1; addr < 127; addr++)
  {
    if (i2c::probe(addr))
    {
      Serial.print("Found: 0x");
      Serial.println(addr, HEX);
      found++;
    }
    _delay_ms(10);
  }
  Serial.print("Total: ");
  Serial.println(found);
  _delay_ms(5000);
}
