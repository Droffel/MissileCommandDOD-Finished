#pragma once

#include "DataTypes.h"

void Missiles_Init(GameData& game);

void Missiles_Spawn(
    GameData& game,
    Play::Point2f origin,
    Play::Point2f target,
    bool enemy,
    float speed
);

void Missiles_Update(
    GameData& game,
    float dt
);