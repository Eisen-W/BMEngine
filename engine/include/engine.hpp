#pragma once

#include "animation.hpp"
#include "asset_manager.hpp"
#include "display_manager.hpp"
#include "debug.hpp"
#include "engine_collision.hpp"
#include "input_manager.hpp"
#include "intro.hpp"
#include "messagebox.hpp"
#include "moveblock_manager.hpp"
#include "renderer.hpp"
#include "screen_manager.hpp"
#include "tilemap.hpp"
#include "anim_manager.hpp"
#include "loader.hpp"
#include "engine_utils.hpp"
#include "faceset_manager.hpp"
#include "save_manager.hpp"
#include "raycaster.hpp"

// ENGINE VERSION: 1.1

struct Engine{
    AssetManager AM;
    DisplayManager DM;
    Debug dbg;
    Mpoint mousepoint;
    Intro intro;
    Tilemap TM;
    Animation Anim; // OLD & NOT RECOMMENDED
    TextBox TB;
    MadLoader madloader;
    EngineUtils EUtils;
    FacesetManager FaceSM;
    SaveManager SAVE;
    BlockManager moveblock;
    ScreenManager screens;
    Renderer renderer;
    Raycaster raycast; // just for fun because why not
    PixelCollision pxCollision;
    AnimController animation; // NEW
};
extern Engine BME;