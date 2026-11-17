#include "EndScene.h"

EndScene::EndScene(
    Vector2     origin,
    const char *bgHexCode,
    const char *message,
    const char *soundFilepath
)
    : Scene{ origin, bgHexCode }, mMessage{ message },
      mSoundFilepath{ soundFilepath }, mJingle{}
{}

EndScene::~EndScene() { shutdown(); }

void EndScene::initialise()
{
    mGameState.fox         = nullptr;
    mGameState.map         = nullptr;
    mGameState.gate        = nullptr;
    mGameState.lanternsLit = 0;
    mGameState.nextSceneID = NO_SCENE;

    mJingle = LoadSound(mSoundFilepath);
    PlaySound(mJingle);
}

void EndScene::update(float deltaTime) {}

void EndScene::render()
{
    const char *prompt = "Press ENTER to return to the menu";

    DrawText(
        mMessage,
        mOrigin.x - MeasureText(mMessage, MESSAGE_FONT_SIZE) / 2.0f,
        mOrigin.y - 110.0f,
        MESSAGE_FONT_SIZE,
        WHITE
    );

    DrawText(
        prompt,
        mOrigin.x - MeasureText(prompt, PROMPT_FONT_SIZE) / 2.0f,
        mOrigin.y + 40.0f,
        PROMPT_FONT_SIZE,
        ColorFromHex("#FFDE6E")
    );
}

void EndScene::shutdown()
{
    UnloadSound(mJingle);
    mJingle = {};
}
