#include "Input.h"

#include "Targets.h"
#include "Missiles.h"
// This function checks for player input (mouse clicks) and translates it into game actions (spawning player missiles from the closest base with ammo to the mouse position).
// It also updates the mouse state to track whether the mouse button is currently down or not,
// so that we only spawn a missile on the initial click and not on every frame while the mouse button is held down.
void Input_Update(GameData& game)
{
    //Read current mouse state.
    bool mouseDown = Play::GetMouseButton(Play::LEFT);
    //Detect a fresh click instead of holding the button.
    if (mouseDown && !game.mouseWasDown)
    {
        Play::Point2f mousePos = Play::GetMousePos();
		//Find the closest base with ammo to the mouse position.
        int baseIndex =
            Targets_FindClosestBaseWithAmmo(
                game,
                mousePos
            );

        if (baseIndex != -1)
        {
            Play::Point2f origin =
                game.targets.pos[baseIndex];
			//launch a player missile from the base to the mouse position.
            Missiles_Spawn(
                game,
                origin,
                mousePos,
                false,
                PLAYER_MISSILE_SPEED
            );
            //Consume ammo.
            game.targets.ammo[baseIndex]--;
            //reset reload timer so the base starts reloading.
            game.targets.reloadTimer[baseIndex] = 0.0f;
        }
    }

    game.mouseWasDown = mouseDown;
}