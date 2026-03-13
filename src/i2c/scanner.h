#pragma once

#include <stdint.h>

namespace i2c
{
void init(uint32_t scl);
bool probe(uint8_t addr);
}