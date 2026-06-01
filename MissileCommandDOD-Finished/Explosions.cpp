#include "Explosions.h"
#include "Targets.h"
// We could split this into separate header and source files for player and enemy explosions,
static float DistanceSquared(Play::Point2f a, Play::Point2f b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;

    return dx * dx + dy * dy;
}
//but since they have a lot of common functionality and only a few differences (damage targets for player explosions),
void Explosions_Init(GameData& game)
{
    for (int i = 0; i < MAX_EXPLOSIONS; i++)
    {
        game.explosions.active[i] = false;
        game.explosions.damageDone[i] = false;
        game.explosions.damageTargets[i] = false;
    }
}
// it makes more sense to keep them together and just use a damage flag to differentiate them
void Explosions_Spawn(GameData& game, Play::Point2f pos, bool damageTargets)
{
    for (int i = 0; i < MAX_EXPLOSIONS; i++)
    {
        if (!game.explosions.active[i])
        {
            game.explosions.active[i] = true;
            game.explosions.pos[i] = pos;
            game.explosions.radius[i] = 1.0f;
            game.explosions.damageDone[i] = false;
            game.explosions.damageTargets[i] = damageTargets;

            return;
        }
    }
}
// This is where we can also add any additional functionality we want for explosions, such as sound effects, particle effects, etc.
void Explosions_Update(GameData& game, float dt)
{
    for (int e = 0; e < MAX_EXPLOSIONS; e++)
    {
        if (!game.explosions.active[e])
            continue;

        if (!game.explosions.damageDone[e])
        {
            float r2 = EXPLOSION_MAX_RADIUS * EXPLOSION_MAX_RADIUS;

            for (int m = 0; m < MAX_MISSILES; m++)
            {
                if (!game.missiles.active[m])
                    continue;

                if (!game.missiles.enemy[m])
                    continue;

                if (DistanceSquared(game.explosions.pos[e], game.missiles.pos[m]) <= r2)
                {
                    game.missiles.active[m] = false;
                    game.score += 25;
                }
            }

            if (game.explosions.damageTargets[e])
            {
                Targets_DamageAt(
                    game,
                    game.explosions.pos[e],
                    EXPLOSION_MAX_RADIUS,
                    EXPLOSION_DAMAGE
                );
            }

            game.explosions.damageDone[e] = true;
        }

        game.explosions.radius[e] += EXPLOSION_GROW_SPEED * dt;

        if (game.explosions.radius[e] >= EXPLOSION_MAX_RADIUS)
        {
            game.explosions.active[e] = false;
        }
    }
}