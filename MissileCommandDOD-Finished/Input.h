#pragma once

#include "DataTypes.h"
// Function declarations for the input system, which handles player input and translates it into game actions.
// We could split this into separate header and source files for different types of input (mouse, keyboard, gamepad),
// but since they all have the same goal of translating player input into game actions, it makes more sense to keep them together and just use different functions for each type of input
void Input_Update(GameData& game);