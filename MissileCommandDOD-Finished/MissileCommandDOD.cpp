#include "game.h"

void MainGameEntry(PLAY_IGNORE_COMMAND_LINE)
{
    Play::CreateManager(
        DISPLAY_WIDTH,
        DISPLAY_HEIGHT,
        DISPLAY_SCALE
    );

    setupScene();
}

bool MainGameUpdate(float elapsedTime)
{
    Play::ClearDrawingBuffer(Play::cBlack);

    stepFrame(elapsedTime);

    Play::PresentDrawingBuffer();

    return Play::KeyDown(Play::KEY_ESCAPE);
}

int MainGameExit(void)
{
    Play::DestroyManager();

    return PLAY_OK;
}