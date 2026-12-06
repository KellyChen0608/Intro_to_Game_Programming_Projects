#include "EndScene.h"

EndScene::EndScene(
    Vector2     origin,
    const char *bgHexCode,
    const char *message,
    const char *caption,
    const char *backgroundFilepath,
    const char *soundFilepath
)
    : Scene{ origin, bgHexCode }, mMessage{ message }, mCaption{ caption },
      mBackgroundFilepath{ backgroundFilepath },
      mSoundFilepath{ soundFilepath }, mBackground{}, mJingle{}
{}

EndScene::~EndScene() { shutdown(); }

void EndScene::initialise()
{
    mGameState.player      = nullptr;
    mGameState.map         = nullptr;
    mGameState.lamp        = nullptr;
    mGameState.isDying     = false;
    mGameState.nextSceneID = NO_SCENE;

    mBackground = LoadTexture(mBackgroundFilepath);

    mJingle = LoadSound(mSoundFilepath);
    PlaySound(mJingle);
}

void EndScene::update(float deltaTime) {}

void EndScene::drawCentred(const char *text, float y, int fontSize, Color colour)
{
    DrawText(
        text,
        mOrigin.x - MeasureText(text, fontSize) / 2.0f,
        y,
        fontSize,
        colour
    );
}

void EndScene::render()
{
    DrawTexturePro(
        mBackground,
        { 0.0f, 0.0f, static_cast<float>(mBackground.width),
          static_cast<float>(mBackground.height) },
        { 0.0f, 0.0f, mOrigin.x * 2.0f, mOrigin.y * 2.0f },
        { 0.0f, 0.0f }, 0.0f, WHITE
    );

    DrawRectangle(0, 60, mOrigin.x * 2.0f, 170, Fade(BLACK, PANEL_ALPHA));

    drawCentred(mMessage, 80.0f, MESSAGE_FONT_SIZE, WHITE);
    drawCentred(mCaption, 166.0f, CAPTION_FONT_SIZE, ColorFromHex("#D8DCE8"));
    drawCentred(
        "Press ENTER to return to the menu", 198.0f, PROMPT_FONT_SIZE,
        ColorFromHex("#FFDE6E")
    );
}

void EndScene::shutdown()
{
    UnloadTexture(mBackground);
    mBackground = {};

    UnloadSound(mJingle);
    mJingle = {};
}
