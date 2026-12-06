#include "Menu.h"

Menu::Menu()
    : Scene{ { 0.0f, 0.0f }, "#000000" }, mBackground{}, mBlinkTimer{ 0.0f }
{}

Menu::Menu(Vector2 origin, const char *bgHexCode)
    : Scene{ origin, bgHexCode }, mBackground{}, mBlinkTimer{ 0.0f }
{}

Menu::~Menu() { shutdown(); }

void Menu::initialise()
{
    mGameState.player      = nullptr;
    mGameState.map         = nullptr;
    mGameState.lamp        = nullptr;
    mGameState.isDying     = false;
    mGameState.nextSceneID = NO_SCENE;

    mBlinkTimer = 0.0f;
    mBackground = LoadTexture("assets/menu_background.png");

    mGameState.bgm = LoadMusicStream("assets/bgm_menu.wav");
    SetMusicVolume(mGameState.bgm, MUSIC_VOLUME);
    PlayMusicStream(mGameState.bgm);
}

void Menu::update(float deltaTime)
{
    UpdateMusicStream(mGameState.bgm);

    mBlinkTimer += deltaTime;

    if (mBlinkTimer >= BLINK_PERIOD) mBlinkTimer = 0.0f;
}

void Menu::drawCentred(const char *text, float y, int fontSize, Color colour)
{
    DrawText(
        text,
        mOrigin.x - MeasureText(text, fontSize) / 2.0f,
        y,
        fontSize,
        colour
    );
}

void Menu::render()
{
    DrawTexturePro(
        mBackground,
        { 0.0f, 0.0f, static_cast<float>(mBackground.width),
          static_cast<float>(mBackground.height) },
        { 0.0f, 0.0f, mOrigin.x * 2.0f, mOrigin.y * 2.0f },
        { 0.0f, 0.0f }, 0.0f, WHITE
    );

    DrawRectangle(0, 40, mOrigin.x * 2.0f, 190, Fade(BLACK, PANEL_ALPHA));
    DrawRectangle(0, 392, mOrigin.x * 2.0f, 176, Fade(BLACK, PANEL_ALPHA));

    drawCentred("ACHROMA", 58.0f, TITLE_FONT_SIZE, WHITE);
    drawCentred(
        "They drained the colour out of the world. Take it back.",
        182.0f, SUBTITLE_FONT_SIZE, ColorFromHex("#B8BCC8")
    );

    if (mBlinkTimer < BLINK_PERIOD * 0.65f)
        drawCentred(
            "Press ENTER to start", 290.0f, PROMPT_FONT_SIZE,
            ColorFromHex("#FF3030")
        );

    drawCentred(
        "WASD: move     MOUSE or ARROW KEYS: aim your flashlight     SPACE: light on / off",
        408.0f, HINT_FONT_SIZE, WHITE
    );
    drawCentred(
        "Light the lamp on each of the three factory floors to bring the colour back.",
        442.0f, HINT_FONT_SIZE, ColorFromHex("#B8BCC8")
    );
    drawCentred(
        "Floor 1: follow the arrow to the lamp and shine on it. Never light up a guard.",
        476.0f, HINT_FONT_SIZE, ColorFromHex("#B8BCC8")
    );
    drawCentred(
        "Floor 2: wisps follow your light. Lead four of them to the lamp past the drainers.",
        504.0f, HINT_FONT_SIZE, ColorFromHex("#B8BCC8")
    );
    drawCentred(
        "Floor 3: stand by the lamp to charge it. Mannequins freeze only while you light them.",
        532.0f, HINT_FONT_SIZE, ColorFromHex("#B8BCC8")
    );
}

void Menu::shutdown()
{
    UnloadTexture(mBackground);
    mBackground = {};

    UnloadMusicStream(mGameState.bgm);
    mGameState.bgm = {};
}
