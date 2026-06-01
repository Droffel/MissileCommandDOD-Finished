#pragma once

#include "Play.h"
#include "Constants.h"

//initializes the entire game state.
void setupScene();
//Called once every frame
//Updates all systems and renders the game.
void stepFrame(float elapsedTime);