#ifndef MENU_H
#define MENU_H

#include "Scene.h"

class Menu : public Scene
{
public:
    static constexpr int TITLE_FONT_SIZE  = 80,
                         PROMPT_FONT_SIZE = 30,
                         HINT_FONT_SIZE   = 20;

    Menu();
    Menu(Vector2 origin, const char *bgHexCode);
    ~Menu();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
};

#endif
