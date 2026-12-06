#ifndef STORY_H
#define STORY_H

#include "Scene.h"

struct StoryPage
{
    const char *imageFilepath;
    const char *firstLine;
    const char *secondLine;
};

class Story : public Scene
{
private:
    std::vector<StoryPage> mPages;
    std::vector<Texture2D> mImages;
    SceneID                mFollowingSceneID;
    Sound                  mPageSound;
    int                    mCurrentPage;
    float                  mPageTime;

    void drawCentred(const char *text, float y, int fontSize, Color colour);

public:
    static constexpr int LINE_FONT_SIZE   = 20,
                         PROMPT_FONT_SIZE = 18,
                         PANEL_TOP        = 480,
                         PANEL_HEIGHT     = 120;

    static constexpr float MUSIC_VOLUME = 0.5f,
                           FADE_TIME    = 0.6f,
                           FIRST_LINE   = 496.0f,
                           SECOND_LINE  = 526.0f,
                           PROMPT_LINE  = 568.0f;

    Story(
        Vector2                origin,
        const char            *bgHexCode,
        SceneID                followingSceneID,
        std::vector<StoryPage> pages
    );
    ~Story();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
    void advance() override;
};

#endif
