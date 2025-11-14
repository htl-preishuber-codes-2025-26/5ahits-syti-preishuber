//******************************************************************************
// Contains devlepment board specific constants and definitions
//******************************************************************************

#pragma once

namespace DevBoardDefinitons {
    // Communication: Serial
    const unsigned long SERIAL_BAUD = 115200;

    // Liquid Crystal Display I2C
    const int LCD_ADDR = 0x27;
    const int LCD_COLS = 16;
    const int LCD_ROWS = 2;
}
 