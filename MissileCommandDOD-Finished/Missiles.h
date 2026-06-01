#pragma once

#include "DataTypes.h"
//missile system.
//Responsible for creating, updating and destroying missiles.

//Initializes all missile slots.
void Missiles_Init(GameData& game);

//Creates a missile travelling from origin to target.
void Missiles_Spawn(
    GameData& game,
    Play::Point2f origin,
    Play::Point2f target,
    bool enemy,
    float speed
);
//Updates all active missiles and creates explosions
//When they reach their destination.
void Missiles_Update(
    GameData& game,
    float dt
);