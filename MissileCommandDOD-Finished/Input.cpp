#include "Input.h"

#include "Targets.h"
#include "Missiles.h"

void Input_Update(GameData& game)
{
    bool mouseDown = Play::GetMouseButton(Play::LEFT);

    if (mouseDown && !game.mouseWasDown)
    {
        Play::Point2f mousePos = Play::GetMousePos();

        int baseIndex =
            Targets_FindClosestBaseWithAmmo(
                game,
                mousePos
            );

        if (baseIndex != -1)
        {
            Play::Point2f origin =
                game.targets.pos[baseIndex];

            Missiles_Spawn(
                game,
                origin,
                mousePos,
                false,
                PLAYER_MISSILE_SPEED
            );

            game.targets.ammo[baseIndex]--;

            game.targets.reloadTimer[baseIndex] = 0.0f;
        }
    }

    game.mouseWasDown = mouseDown;
}