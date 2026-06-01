#define PLAY_IMPLEMENTATION
#include "Play.h"

#include "game.h"

#include "DataTypes.h"
#include "Targets.h"
#include "Missiles.h"
#include "Explosions.h"
#include "Input.h"
#include "Rendering.h"
// The main game data structure, which holds all the data for the game. This is passed around to all the different systems that need it, and is where we can add any additional data we need for the game, such as sprites, score, timers, etc.
static GameData game;
//Spawns enemy missiles at regular intervals.
//As the game progresses, missiles spawn more frequently.
//and travel faster to gradually increase difficulty.
static void SpawnEnemyIfNeeded(float dt)
{
    game.enemySpawnTimer += dt;

    if (game.enemySpawnTimer < game.enemySpawnTime)
        return;

    game.enemySpawnTimer = 0.0f;

    Play::Point2f origin =
    {
        static_cast<float>(Play::RandomRoll(DISPLAY_WIDTH)),
        static_cast<float>(DISPLAY_HEIGHT)
    };

    Play::Point2f target =
        Targets_GetRandomAliveTarget(game);

    Missiles_Spawn(
        game,
        origin,
        target,
        true,
        game.enemySpeed
    );

    game.enemySpawnTime -= ENEMY_SPAWN_DECREASE;

    if (game.enemySpawnTime < ENEMY_MIN_SPAWN_TIME)
    {
        game.enemySpawnTime = ENEMY_MIN_SPAWN_TIME;
    }

    game.enemySpeed += ENEMY_SPEED_INCREASE;
}
//Initializes all game systems and resets the game state.
//Called once when the game starts.
void setupScene()
{
    game = GameData();

    Targets_Init(game);
    Missiles_Init(game);
    Explosions_Init(game);
}
//Main game update function.
//Updates all game systems and renders the game.
void stepFrame(float elapsedTime)
{
    Input_Update(game);

    Targets_UpdateReload(
        game,
        elapsedTime
    );

    SpawnEnemyIfNeeded(elapsedTime);

    Missiles_Update(
        game,
        elapsedTime
    );

    Explosions_Update(
        game,
        elapsedTime
    );

    Rendering_Draw(game);
}