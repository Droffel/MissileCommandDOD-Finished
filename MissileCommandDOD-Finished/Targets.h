#pragma once

#include "DataTypes.h"

//Target system.
//Handles cities, missile bases, ammunition and damage.

//Creates all cities and missile bases.
void Targets_Init(GameData& game);

//Reloads ammunition for missile bases over time.
void Targets_UpdateReload(
    GameData& game,
    float dt
);

//Returns the closest living base with ammunition.
int Targets_FindClosestBaseWithAmmo(
    GameData& game,
    Play::Point2f target
);
//Returns a random living target for enemy missiles.
Play::Point2f Targets_GetRandomAliveTarget(
    GameData& game
);
//Applies damage to all targets inside a radius.
void Targets_DamageAt(
    GameData& game,
    Play::Point2f pos,
    float radius,
    int damage
);