#pragma once

#include "raylib.h"
#include <string>
#include <unordered_map>
#include <vector>

// NEW
struct AnimClip
{
    std::string texturePath;
    int first = 0;
    int last = 0;
    int framesPerRow = 1;
    float frameW = 0.0f;
    float frameH = 0.0f;
    float speed = 0.1f;
    bool loop = true;
    std::vector<Rectangle> customFrames; 
};

struct AnimState
{
    AnimClip clip;
    int current = 0;
    float timer = 0.0f;
    bool finished = false;
};

class AnimController
{
    public:
    void addClip(const std::string& name, AnimClip clip);
    void Play(const std::string& name);
    void ForcePlay(const std::string& name);
    void Update(float dt);
    void Draw(Rectangle dest, int dir = 1, Vector2 origin = {0,0}, 
                float rotation = 0.0f, Color tint = WHITE
    );


    bool isFinished() const { return state.finished; }
    const std::string& current() const {return currentName; }
    
    Rectangle getFrame() const;

    const AnimClip* getClipInfo(const std::string& name) const;
    const AnimClip* getCurrentClip() const;
    int getCurrentFrame() const {return state.current; }

    private:
    std::unordered_map<std::string, AnimClip> clips;
    AnimState state;
    std::string currentName;


};