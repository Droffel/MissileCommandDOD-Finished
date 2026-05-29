#pragma once

#include "Play.h"
#include "Constants.h"

#include <array>

enum TargetType
{
    TARGET_CITY,
    TARGET_BASE
};

struct TargetData
{
    std::array<Play::Point2f, TARGET_COUNT> pos;
    std::array<bool, TARGET_COUNT> alive;
    std::array<TargetType, TARGET_COUNT> type;

    std::array<int, TARGET_COUNT> ammo;
    std::array<float, TARGET_COUNT> reloadTimer;
};

struct MissileData
{
    std::array<Play::Point2f, MAX_MISSILES> pos;
    std::array<Play::Point2f, MAX_MISSILES> origin;
    std::array<Play::Point2f, MAX_MISSILES> target;

    std::array<Play::Vector2f, MAX_MISSILES> velocity;

    std::array<bool, MAX_MISSILES> active;
    std::array<bool, MAX_MISSILES> enemy;
};

struct ExplosionData
{
    std::array<Play::Point2f, MAX_EXPLOSIONS> pos;
    std::array<float, MAX_EXPLOSIONS> radius;

    std::array<bool, MAX_EXPLOSIONS> active;
    std::array<bool, MAX_EXPLOSIONS> damageDone;
    std::array<bool, MAX_EXPLOSIONS> damageTargets;
};

struct GameData
{
    TargetData targets;
    MissileData missiles;
    ExplosionData explosions;

    int citySprite = -1;
    int baseSprite = -1;
    int rubbleSprite = -1;

    int score = 0;

    bool mouseWasDown = false;

    float enemySpawnTimer = 0.0f;
    float enemySpawnTime = ENEMY_START_SPAWN_TIME;
    float enemySpeed = ENEMY_START_SPEED;
};