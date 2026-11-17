#include "Menu.h"

Menu::Menu()
    : Scene{ { 0.0f, 0.0f }, "#000000" }
{}

Menu::Menu(Vector2 origin, const char *bgHexCode)
    : Scene{ origin, bgHexCode }
{}

Menu::~Menu() { shutdown(); }

void Menu::initialise()
{
    mGameState.fox         = nullptr;
    mGameState.map         = nullptr;
    mGameState.gate        = nullptr;
    mGameState.lanternsLit = 0;
    mGameState.nextSceneID = NO_SCENE;
}

void Menu::update(float deltaTime) {}

void Menu::render()
{
    const char *title  = "LANTERN FOREST";
    const char *prompt = "Press ENTER to start";
    const char *move   = "A / D or arrow keys to move, W or SPACE to jump";
    const char *goal   = "Jump on the creatures of the dark and reach the gate";

    DrawText(
        title,
        mOrigin.x - MeasureText(title, TITLE_FONT_SIZE) / 2.0f,
        mOrigin.y - 150.0f,
        TITLE_FONT_SIZE,
        ColorFromHex("#FFDE6E")
    );

    DrawText(
        prompt,
        mOrigin.x - MeasureText(prompt, PROMPT_FONT_SIZE) / 2.0f,
        mOrigin.y,
        PROMPT_FONT_SIZE,
        WHITE
    );

    DrawText(
        move,
        mOrigin.x - MeasureText(move, HINT_FONT_SIZE) / 2.0f,
        mOrigin.y + 110.0f,
        HINT_FONT_SIZE,
        ColorFromHex("#9AA6D8")
    );

    DrawText(
        goal,
        mOrigin.x - MeasureText(goal, HINT_FONT_SIZE) / 2.0f,
        mOrigin.y + 145.0f,
        HINT_FONT_SIZE,
        ColorFromHex("#9AA6D8")
    );
}

void Menu::shutdown() {}
