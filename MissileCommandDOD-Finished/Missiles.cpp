#include "Missiles.h"
#include "Explosions.h"

#include <cmath>

static float DistanceSquared(Play::Point2f a, Play::Point2f b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;

    return dx * dx + dy * dy;
}

static Play::Vector2f DirectionTo(
    Play::Point2f from,
    Play::Point2f to)
{
    Play::Vector2f dir = to - from;

    float len =
        std::sqrt(dir.x * dir.x + dir.y * dir.y);

    if (len <= 0.001f)
        return Play::Vector2f(0, 0);

    return Play::Vector2f(
        dir.x / len,
        dir.y / len
    );
}

void Missiles_Init(GameData& game)
{
    for (int i = 0; i < MAX_MISSILES; i++)
    {
        game.missiles.active[i] = false;
        game.missiles.enemy[i] = false;
    }
}

void Missiles_Spawn(
    GameData& game,
    Play::Point2f origin,
    Play::Point2f target,
    bool enemy,
    float speed)
{
    for (int i = 0; i < MAX_MISSILES; i++)
    {
        if (!game.missiles.active[i])
        {
            game.missiles.active[i] = true;
            game.missiles.enemy[i] = enemy;

            game.missiles.origin[i] = origin;
            game.missiles.pos[i] = origin;
            game.missiles.target[i] = target;

            game.missiles.velocity[i] =
                DirectionTo(origin, target) * speed;

            return;
        }
    }
}

void Missiles_Update(GameData& game, float dt)
{
    for (int i = 0; i < MAX_MISSILES; i++)
    {
        if (!game.missiles.active[i])
            continue;

        game.missiles.pos[i] +=
            game.missiles.velocity[i] * dt;

        if (DistanceSquared(
            game.missiles.pos[i],
            game.missiles.target[i]) <= 9.0f)
        {
            bool damageTargets =
                game.missiles.enemy[i];

            game.missiles.active[i] = false;

            Explosions_Spawn(
                game,
                game.missiles.target[i],
                damageTargets
            );
        }
    }
}