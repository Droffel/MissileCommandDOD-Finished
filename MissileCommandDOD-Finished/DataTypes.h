#pragma once

#include "Play.h"
#include "Constants.h"

#include <array>

//identifies if a target is a city or a base
enum TargetType
{
    TARGET_CITY,
    TARGET_BASE
};

//stores all target-related data using a Structure of Arrays layout
//This improves cache locality compared to storing individual objects
struct TargetData
{
	//Target positions, alive status, and type (city or base)
    std::array<Play::Point2f, TARGET_COUNT> pos;
    std::array<bool, TARGET_COUNT> alive;
    std::array<TargetType, TARGET_COUNT> type;

	//Only used for bases, tracks ammo count and reload timers
    std::array<int, TARGET_COUNT> ammo;
    std::array<float, TARGET_COUNT> reloadTimer;
};

//Stores all missile-related data
struct MissileData
{
	//Current missile positions, origin and target positions (for drawing missile trails), velocity, active status, and enemy flag
    std::array<Play::Point2f, MAX_MISSILES> pos;
    std::array<Play::Point2f, MAX_MISSILES> origin;
    std::array<Play::Point2f, MAX_MISSILES> target;

    //Velocity vector
    std::array<Play::Vector2f, MAX_MISSILES> velocity;
	//is missile active (in flight) or not
    std::array<bool, MAX_MISSILES> active;
    std::array<bool, MAX_MISSILES> enemy;
};

//Stores all explosion-related data
struct ExplosionData
{
    //Explosion centre
    std::array<Play::Point2f, MAX_EXPLOSIONS> pos;
    std::array<float, MAX_EXPLOSIONS> radius;

	//is explosion active or not, has it already done damage to missiles, does it damage targets (player explosions) or not (enemy explosions)
    std::array<bool, MAX_EXPLOSIONS> active;
    std::array<bool, MAX_EXPLOSIONS> damageDone;
    std::array<bool, MAX_EXPLOSIONS> damageTargets;
};

//Central game state shared between all systems
struct GameData
{
    TargetData targets;
    MissileData missiles;
    ExplosionData explosions;

	//Sprite IDs for cities, bases, and rubble (destroyed targets)
    int citySprite = -1;
    int baseSprite = -1;
    int rubbleSprite = -1;

    //player score
    int score = 0;
	//used to track mouse state for spawning player missiles on click
    bool mouseWasDown = false;
	//enemy spawn timer and parameters for increasing spawn rate and speed over time
    float enemySpawnTimer = 0.0f;
    float enemySpawnTime = ENEMY_START_SPAWN_TIME;
    float enemySpeed = ENEMY_START_SPEED;
};