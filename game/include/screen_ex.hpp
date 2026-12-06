// EXAMPLE SCREEN
// Delete it or repurpose it

#pragma once
#include "engine_constants.hpp"

#include "messagebox.hpp"
#include "raylib.h"
#include "renderer.hpp"
#include "screen_manager.hpp"
#include "tilemap.hpp"


class ScreenEx1 : public IScreen
{
    public:
    bool closeScreen = false;

    void Init() override;
    void Update() override;
    void Draw(Renderer& r) override;

    int facingDir = 1;

    private:
    Tilemap levelmap;
    Direction dir = Direction::DOWN;
    bool loadmadfiles = 0;

    TextBoxConfig Tconfig = {
        .box = {16, 340, 608, 124},
        .padding = 8,
        .spacing = 2,
        .fontSize = 20,
        .waitFrames = 10,
        .wordDelay = 0.08f,

        .defaultColor = WHITE,
        .borderColor = WHITE,
        .bgColor = BLACK,
        .promptColor = WHITE,

        .slice = {.active = false}
    };
};

class ScreenEx2 : public IScreen
{
    public:
    bool closeScreen = false;

    void Init() override;
    void Update() override;
    void Draw(Renderer& r) override;
};