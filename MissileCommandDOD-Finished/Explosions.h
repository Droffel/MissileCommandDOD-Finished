#pragma once

#include "DataTypes.h"

void Explosions_Init(GameData& game);

void Explosions_Spawn(
    GameData& game,
    Play::Point2f pos,
    bool damageTargets
);

void Explosions_Update(
    GameData& game,
    float dt
);