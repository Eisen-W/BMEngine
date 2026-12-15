// EXAMPLE SCREEN
// Delete it or repurpose it

#include "screen_ex.hpp"
#include "constants.hpp"
#include "engine.hpp"
#include "engine_constants.hpp"
#include "messagebox.hpp"
#include "raylib.h"
#include "renderer.hpp"
#include <string>

// ============= SCREEN 1 ====================
void ScreenEx1::Init()
{
    // Init Values
    loadmadfiles = false;
    if(loadmadfiles)
    {
        BME.madloader.FLoad("../assets/msg.mad");
        BME.FaceSM.texture = BME.AM.getTexture("../assets/face.png");
        BME.FaceSM.registerFace("EisenW", {0,0,16,16});
    }

    /*
    levelmap.LoadFiles({
                    {"../assets/TOWN_visualBG.csv",MapType::VISUAL, Layer::VISUAL_BG},
                    {"../assets/TOWN_visualFG.csv",MapType::VISUAL, Layer::VISUAL_FG},
                    }, 
                    "../assets/sprite-temp.png", 30, 20
    );
    */

    levelmap.LoadTMX("assets/testlevel.tmx", "assets/", 
        Layer::VISUAL_BG
    );
}

void ScreenEx1::Update()
{
    // Screen switching logic
    if(closeScreen) { closeScreen = false;}
    if(IsKeyPressed(KEY_SPACE))
    {
        nextScreen = "ex2";
        closeScreen = true;
    }

    
    float dt = GetFrameTime();
    BME.TB.Update(dt);
    

    if(IsKeyPressed(KEY_ENTER)) facingDir *= -1;
    // actual update logic
    if(IsKeyPressed(KEY_D)) 
    { 
        printf("pressed D\n");
        levelmap.destroyTile(4,6, levelmap.getVisualLayer(), MapType::VISUAL);
        levelmap.setTile(3,6, 1, levelmap.getVisualLayer(), MapType::VISUAL);
    }

    if(!BME.TB.isActive())
    {
      BME.EUtils.checkAutoDialogue({0,0,640,480});
    }

}

void ScreenEx1::Draw(Renderer& r)
{
    r.Submit(Layer::BACKGROUND, 
        [&]()
        {
            DrawRectangle(0,0, 640, 480, LIME);
        }
    );

    levelmap.DrawTMX(r);
    BME.TB.Draw(r);
}

// ============ SCREEN 2 ====================
void ScreenEx2::Init() {}

void ScreenEx2::Update()
{
    if(closeScreen) {closeScreen = false;}
    if(IsKeyPressed(KEY_SPACE))
    {
        nextScreen = "ex1";
        closeScreen = true;
    }
}

void ScreenEx2::Draw(Renderer& r)
{
    r.Submit(Layer::VISUAL_BG, 
        [&]()
        {
            DrawRectangle(0,0, 640, 480, SKYBLUE);
        }
    );
}
