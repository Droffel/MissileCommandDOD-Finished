#pragma once

#include "DataTypes.h"
// Function declarations for the explosion system, which handles the creation and updating of explosions in the game.
// We could split this into separate header and source files for player and enemy explosions,
// but since they have a lot of common functionality and only a few differences (damage targets for player explosions),
// it makes more sense to keep them together and just use a damage flag to differentiate them
void Explosions_Init(GameData& game);
// Spawns a new explosion at the given position, with the option to damage targets (for player explosions) or not (for enemy explosions)
void Explosions_Spawn(
    GameData& game,
    Play::Point2f pos,
    bool damageTargets
);
// Updates all active explosions, growing their radius and checking for collisions with missiles and targets.
// This is where we can also add any additional functionality we want for explosions, such as sound effects, particle effects, etc.
void Explosions_Update(
    GameData& game,
    float dt
);