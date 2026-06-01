#include "Targets.h"

static float DistanceSquared(Play::Point2f a, Play::Point2f b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;

    return dx * dx + dy * dy;
}
//Load sprite IDs and initialize all cities and bases
void Targets_Init(GameData& game)
{
    game.citySprite = Play::GetSpriteId("city");
    game.baseSprite = Play::GetSpriteId("missile_base");
    game.rubbleSprite = Play::GetSpriteId("rubble");

    game.targets.pos =
    {
        Play::Point2f(35, GROUND_LEVEL),
        Play::Point2f(55, GROUND_LEVEL),
        Play::Point2f(75, GROUND_LEVEL),

        Play::Point2f(160, GROUND_LEVEL),
        Play::Point2f(180, GROUND_LEVEL),
        Play::Point2f(200, GROUND_LEVEL),

        Play::Point2f(15, GROUND_LEVEL),
        Play::Point2f(120, GROUND_LEVEL),
        Play::Point2f(225, GROUND_LEVEL)
    };

    for (int i = 0; i < TARGET_COUNT; i++)
    {
        game.targets.alive[i] = true;
        game.targets.ammo[i] = 0;
        game.targets.reloadTimer[i] = 0.0f;
    }

    for (int i = 0; i < CITY_COUNT; i++)
    {
        game.targets.type[i] = TARGET_CITY;
    }

    for (int i = CITY_COUNT; i < TARGET_COUNT; i++)
    {
        game.targets.type[i] = TARGET_BASE;
        game.targets.ammo[i] = BASE_MAX_AMMO;
    }
}
//Automatically reload base ammunition over time.
void Targets_UpdateReload(GameData& game, float dt)
{
    for (int i = 0; i < TARGET_COUNT; i++)
    {
        if (!game.targets.alive[i])
            continue;

        if (game.targets.type[i] != TARGET_BASE)
            continue;

        if (game.targets.ammo[i] >= BASE_MAX_AMMO)
            continue;

        game.targets.reloadTimer[i] += dt;

        if (game.targets.reloadTimer[i] >= BASE_RELOAD_TIME)
        {
            game.targets.reloadTimer[i] = 0.0f;
            game.targets.ammo[i]++;
        }
    }
}
//Finds the closest living base that still has ammunition.
int Targets_FindClosestBaseWithAmmo(GameData& game, Play::Point2f target)
{
    int bestIndex = -1;
    float bestDistance = 99999999.0f;

    for (int i = 0; i < TARGET_COUNT; i++)
    {
        if (!game.targets.alive[i])
            continue;

        if (game.targets.type[i] != TARGET_BASE)
            continue;

        if (game.targets.ammo[i] <= 0)
            continue;

        float d = DistanceSquared(game.targets.pos[i], target);

        if (d < bestDistance)
        {
            bestDistance = d;
            bestIndex = i;
        }
    }

    return bestIndex;
}
//Chooses a random living city or base for enemy targeting.
Play::Point2f Targets_GetRandomAliveTarget(GameData& game)
{
    for (int tries = 0; tries < 30; tries++)
    {
        int index = Play::RandomRoll(TARGET_COUNT) - 1;

        if (game.targets.alive[index])
        {
            return game.targets.pos[index];
        }
    }

    for (int i = 0; i < TARGET_COUNT; i++)
    {
        if (game.targets.alive[i])
        {
            return game.targets.pos[i];
        }
    }

    return Play::Point2f(DISPLAY_WIDTH / 2, GROUND_LEVEL);
}
//Destroy all targets within the damage radius.
void Targets_DamageAt(GameData& game, Play::Point2f pos, float radius, int damage)
{
    float r2 = radius * radius;

    for (int i = 0; i < TARGET_COUNT; i++)
    {
        if (!game.targets.alive[i])
            continue;

        if (DistanceSquared(game.targets.pos[i], pos) <= r2)
        {
            game.targets.alive[i] = false;
            game.targets.ammo[i] = 0;
        }
    }
}