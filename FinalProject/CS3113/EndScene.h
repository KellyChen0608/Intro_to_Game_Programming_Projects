#ifndef ENDSCENE_H
#define ENDSCENE_H

#include "Scene.h"

class EndScene : public Scene
{
private:
    const char *mMessage;
    const char *mCaption;
    const char *mBackgroundFilepath;
    const char *mSoundFilepath;
    Texture2D   mBackground;
    Sound       mJingle;

    void drawCentred(const char *text, float y, int fontSize, Color colour);

public:
    static constexpr int MESSAGE_FONT_SIZE = 72,
                         CAPTION_FONT_SIZE = 24,
                         PROMPT_FONT_SIZE  = 26;

    static constexpr float PANEL_ALPHA = 0.6f;

    EndScene(
        Vector2     origin,
        const char *bgHexCode,
        const char *message,
        const char *caption,
        const char *backgroundFilepath,
        const char *soundFilepath
    );
    ~EndScene();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
};

#endif
