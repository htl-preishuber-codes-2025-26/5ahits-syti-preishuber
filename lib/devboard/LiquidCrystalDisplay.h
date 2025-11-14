//******************************************************************************
// Contains an static instance of the LiquidCristalDispaly
//******************************************************************************

#pragma once

#include "DevBoardDefinitions.h"

#include <LiquidCrystal_I2C.h>
#include <Wire.h>

namespace LCD {

static LiquidCrystal_I2C display(
  DevBoardDefinitons::LCD_ADDR, 
  DevBoardDefinitons::LCD_COLS,
  DevBoardDefinitons::LCD_ROWS);
}