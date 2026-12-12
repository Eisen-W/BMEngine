#include "animation.hpp"
#include "engine.hpp"
#include "raylib.h"

void AnimController::addClip(const std::string& name, AnimClip clip)
{
    clips[name] = clip;
}

void AnimController::Play(const std::string& name)
{
    if(currentName == name) return; // already playing
    auto it = clips.find(name);
    if(it == clips.end()) return;

    currentName = name;
    state.clip = it->second;
    state.current = it->second.first;
    state.timer = it->second.speed;
    state.finished = false;
}

void AnimController::ForcePlay(const std::string& name)
{
    currentName = "";
    Play(name);
}

void AnimController::Update(float dt)
{
    if(currentName.empty() || state.finished) return;

    state.timer -= dt;
    if(state.timer <= 0.0f)
    {
        state.timer = state.clip.speed;
        state.current++;

        if(state.current > state.clip.last)
        {
            if(state.clip.loop)
            {
                state.current = state.clip.first;
            }
            else {
                state.current = state.clip.last;
                state.finished = true;
            }
        }
    }
}

void AnimController::Draw(Rectangle dest, int dir, Vector2 origin,
                float rotation, Color tint
)
{
    if(currentName.empty()) return;
    Texture2D& tex = BME.AM.getTexture(state.clip.texturePath);

    Rectangle src = getFrame();
    if(dir < 0)
    {
        src.x += src.width;
        src.width *= -1.0f;
    }

    DrawTexturePro(tex, src, dest, origin, rotation, tint);
}

Rectangle AnimController::getFrame() const
{
    const auto& c = state.clip;

    if(!c.customFrames.empty() && state.current >= 0 && state.current < (int)c.customFrames.size())
    {
        return c.customFrames[state.current];
    }

    int x = (state.current % c.framesPerRow) * c.frameW;
    int y = (state.current / c.framesPerRow) * c.frameH;

    return Rectangle{(float)x, (float)y, (float)c.frameW, (float)c.frameH};
}

// getters
const AnimClip* AnimController::getClipInfo(const std::string& name) const
{
    auto it = clips.find(name);
    return it != clips.end() ? &it->second : nullptr;
}

const AnimClip* AnimController::getCurrentClip() const
{
    if(currentName.empty()) return nullptr;
    return &state.clip;
}