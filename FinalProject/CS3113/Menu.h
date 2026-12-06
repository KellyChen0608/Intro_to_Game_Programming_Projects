#ifndef MENU_H
#define MENU_H

#include "Scene.h"

class Menu : public Scene
{
private:
    Texture2D mBackground;
    float     mBlinkTimer;

    void drawCentred(const char *text, float y, int fontSize, Color colour);

public:
    static constexpr int TITLE_FONT_SIZE    = 110,
                         SUBTITLE_FONT_SIZE = 24,
                         PROMPT_FONT_SIZE   = 30,
                         HINT_FONT_SIZE     = 19;

    static constexpr float MUSIC_VOLUME = 0.5f,
                           BLINK_PERIOD = 1.2f,
                           PANEL_ALPHA  = 0.62f;

    Menu();
    Menu(Vector2 origin, const char *bgHexCode);
    ~Menu();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
};

#endif
