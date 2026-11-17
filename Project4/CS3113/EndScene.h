#ifndef ENDSCENE_H
#define ENDSCENE_H

#include "Scene.h"

class EndScene : public Scene
{
private:
    const char *mMessage;
    const char *mSoundFilepath;
    Sound       mJingle;

public:
    static constexpr int MESSAGE_FONT_SIZE = 80,
                         PROMPT_FONT_SIZE  = 30;

    EndScene(
        Vector2     origin,
        const char *bgHexCode,
        const char *message,
        const char *soundFilepath
    );
    ~EndScene();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
};

#endif
