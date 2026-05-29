#pragma once

#include "DataTypes.h"

void Targets_Init(GameData& game);

void Targets_UpdateReload(
    GameData& game,
    float dt
);

int Targets_FindClosestBaseWithAmmo(
    GameData& game,
    Play::Point2f target
);

Play::Point2f Targets_GetRandomAliveTarget(
    GameData& game
);

void Targets_DamageAt(
    GameData& game,
    Play::Point2f pos,
    float radius,
    int damage
);