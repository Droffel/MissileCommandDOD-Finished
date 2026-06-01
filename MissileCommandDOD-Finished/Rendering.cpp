#include "Rendering.h"

#include <string>
//Draws the yellow ground strip at the bottom of the level.
static void DrawGround()
{
    Play::DrawRect(
        Play::Point2f(0, 0),
        Play::Point2f(DISPLAY_WIDTH, GROUND_LEVEL),
        Play::cYellow,
        true
    );
}
//Draws all cities and missile bases.
static void DrawTargets(GameData& game)
{
    for (int i = 0; i < TARGET_COUNT; i++)
    {
        Play::Point2f p = game.targets.pos[i];

        if (!game.targets.alive[i])
        {
            Play::DrawSprite(
                game.rubbleSprite,
                p,
                0
            );

            continue;
        }

        if (game.targets.type[i] == TARGET_CITY)
        {
            Play::DrawSprite(
                game.citySprite,
                p,
                0
            );
        }
        else
        {
            Play::DrawSprite(
                game.baseSprite,
                p,
                0
            );

            std::string ammoText =
                std::to_string(game.targets.ammo[i]);

            Play::DrawDebugText(
                Play::Point2f(p.x, p.y + 16),
                ammoText.c_str(),
                Play::cWhite,
                true
            );
        }
    }
}
//Draws missile trails and missile heads.
static void DrawMissiles(GameData& game)
{
    for (int i = 0; i < MAX_MISSILES; i++)
    {
        if (!game.missiles.active[i])
            continue;

        Play::Colour colour =
            game.missiles.enemy[i]
            ? Play::cRed
            : Play::cBlue;

        Play::DrawLine(
            game.missiles.origin[i],
            game.missiles.pos[i],
            colour
        );

        Play::DrawCircle(
            game.missiles.pos[i],
            1,
            Play::cWhite
        );

        if (!game.missiles.enemy[i])
        {
            Play::DrawCircle(
                game.missiles.target[i],
                2,
                Play::cBlue
            );
        }
    }
}
//Draws expanding explosion circles.
static void DrawExplosions(GameData& game)
{
    for (int i = 0; i < MAX_EXPLOSIONS; i++)
    {
        if (!game.explosions.active[i])
            continue;

        Play::DrawCircle(
            game.explosions.pos[i],
            static_cast<int>(
                game.explosions.radius[i]
                ),
            Play::cYellow
        );
    }
}
//Draws the players aiming reticle.
static void DrawReticle()
{
    Play::Point2f p =
        Play::GetMousePos();

    Play::DrawLine(
        p + Play::Vector2f(-3, 0),
        p + Play::Vector2f(3, 0),
        Play::cGreen
    );

    Play::DrawLine(
        p + Play::Vector2f(0, -3),
        p + Play::Vector2f(0, 3),
        Play::cGreen
    );
}
//Displays the players score.
static void DrawUI(GameData& game)
{
    std::string scoreText =
        "SCORE: " +
        std::to_string(game.score);

    Play::DrawDebugText(
        Play::Point2f(
            DISPLAY_WIDTH / 2,
            DISPLAY_HEIGHT - 14
        ),
        scoreText.c_str(),
        Play::cWhite,
        true
    );
}
//Master rendering function.
//Draws all visual game elements in the correct order.
void Rendering_Draw(GameData& game)
{
    DrawGround();
    DrawTargets(game);
    DrawMissiles(game);
    DrawExplosions(game);
    DrawReticle();
    DrawUI(game);
}