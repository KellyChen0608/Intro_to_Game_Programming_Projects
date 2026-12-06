#include "Story.h"

Story::Story(
    Vector2                origin,
    const char            *bgHexCode,
    SceneID                followingSceneID,
    std::vector<StoryPage> pages
)
    : Scene{ origin, bgHexCode }, mPages{ pages }, mImages{},
      mFollowingSceneID{ followingSceneID }, mPageSound{}, mCurrentPage{ 0 },
      mPageTime{ 0.0f }
{}

Story::~Story() { shutdown(); }

void Story::initialise()
{
    mGameState.player      = nullptr;
    mGameState.map         = nullptr;
    mGameState.lamp        = nullptr;
    mGameState.isDying     = false;
    mGameState.nextSceneID = NO_SCENE;

    mCurrentPage = 0;
    mPageTime    = 0.0f;

    for (const StoryPage &page : mPages)
        mImages.push_back(LoadTexture(page.imageFilepath));

    mPageSound = LoadSound("assets/click.wav");

    mGameState.bgm = LoadMusicStream("assets/bgm_menu.wav");
    SetMusicVolume(mGameState.bgm, MUSIC_VOLUME);
    PlayMusicStream(mGameState.bgm);
}

void Story::update(float deltaTime)
{
    UpdateMusicStream(mGameState.bgm);

    mPageTime += deltaTime;
}

void Story::advance()
{
    if (mGameState.nextSceneID != NO_SCENE) return;

    PlaySound(mPageSound);

    if (mCurrentPage + 1 >= static_cast<int>(mPages.size()))
    {
        mGameState.nextSceneID = mFollowingSceneID;
        return;
    }

    mCurrentPage++;
    mPageTime = 0.0f;
}

void Story::drawCentred(const char *text, float y, int fontSize, Color colour)
{
    DrawText(
        text,
        mOrigin.x - MeasureText(text, fontSize) / 2.0f,
        y,
        fontSize,
        colour
    );
}

void Story::render()
{
    if (mImages.empty()) return;

    Texture2D image = mImages[mCurrentPage];

    DrawTexturePro(
        image,
        { 0.0f, 0.0f, static_cast<float>(image.width),
          static_cast<float>(image.height) },
        { 0.0f, 0.0f, mOrigin.x * 2.0f, static_cast<float>(PANEL_TOP) },
        { 0.0f, 0.0f }, 0.0f, WHITE
    );

    DrawRectangle(0, PANEL_TOP, mOrigin.x * 2.0f, PANEL_HEIGHT, BLACK);

    drawCentred(mPages[mCurrentPage].firstLine, FIRST_LINE, LINE_FONT_SIZE, WHITE);
    drawCentred(mPages[mCurrentPage].secondLine, SECOND_LINE, LINE_FONT_SIZE, WHITE);
    drawCentred(
        TextFormat(
            "Press ENTER to continue   (%d / %d)", mCurrentPage + 1,
            static_cast<int>(mPages.size())
        ),
        PROMPT_LINE, PROMPT_FONT_SIZE, ColorFromHex("#FFDE6E")
    );

    if (mPageTime < FADE_TIME)
        DrawRectangle(
            0, 0, mOrigin.x * 2.0f, mOrigin.y * 2.0f,
            Fade(BLACK, 1.0f - mPageTime / FADE_TIME)
        );
}

void Story::shutdown()
{
    for (Texture2D &image : mImages) UnloadTexture(image);
    mImages.clear();

    UnloadSound(mPageSound);
    mPageSound = {};

    UnloadMusicStream(mGameState.bgm);
    mGameState.bgm = {};
}
