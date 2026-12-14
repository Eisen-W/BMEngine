#include "asset_manager.hpp"
#include "raylib.h"
#include "raymedia.h"
#include <string>

Texture2D& AssetManager::getTexture(const std::string& path)
{
    if(textures.find(path) == textures.end())
    {
        textures[path] = LoadTexture(path.c_str());
        SetTextureFilter(textures[path], TEXTURE_FILTER_POINT);
    }
    return textures[path];
}

Font& AssetManager::getFont(const std::string& path)
{
    if(fonts.find(path) == fonts.end())
    {
        fonts[path] = LoadFont(path.c_str());
        //fonts[path] = LoadFontEx(path.c_str(), 32, NULL, 0);
        SetTextureFilter(fonts[path].texture, TEXTURE_FILTER_POINT);
    }
    return fonts[path];
}

Font& AssetManager::getFontEx(const std::string& path, int FontSize, std::vector<int> codepoints)
{
    std::string key = path + "@" + std::to_string(FontSize);
    if(fonts.find(key) == fonts.end())
    {
        fonts[key] = LoadFontEx(path.c_str(), FontSize, codepoints.data(), codepoints.size());
        SetTextureFilter(fonts[key].texture, TEXTURE_FILTER_POINT);
    }
    return fonts[key];
}

Sound& AssetManager::getSound(const std::string& path)
{
    if(sounds.find(path) == sounds.end())
    {
        sounds[path] = LoadSound(path.c_str());
    }
    return sounds[path];
}

Music& AssetManager::getMusic(const std::string &path)
{
    if(music.find(path) == music.end())
    {
        music[path] = LoadMusicStream(path.c_str());
    }
    return music[path];
    // use "UpdateMusicStream(music_path)" in update function load next bytes
}

Model& AssetManager::getModel(const std::string& path)
{
    if(model.find(path) == model.end())
    {
        model[path] = LoadModel(path.c_str());
    }
    return model[path];
}

Image& AssetManager::getImage(const std::string& path)
{
    if(image.find(path) == image.end())
    {
        image[path] = LoadImage(path.c_str());
    }
    return image[path];
}

Color* AssetManager::getImagePixels(const std::string& path)
{
    if(imagePixels.find(path) == imagePixels.end())
    {
        Image& img = getImage(path);
        imagePixels[path] = LoadImageColors(img);
    }
    return imagePixels[path];
}

#ifdef USE_RAYMEDIA
MediaStream& AssetManager::getMedia(const std::string& path)
{
    if(media.find(path) == media.end())
    {
        media[path] = LoadMedia(path.c_str());
    }
    return media[path];
}
#endif

// function overloading
Texture2D&  AssetManager::getTexture(const std::string& key, const Image& img)
{
    auto it = textures.find(key);
    if(it == textures.end())
    {
        Texture2D texture = LoadTextureFromImage(img);
        SetTextureFilter(texture, TEXTURE_FILTER_POINT);
        it = textures.emplace(key, texture).first;
    }
    return it->second;
}

Color* AssetManager::getImagePixels(const std::string& key, const Image& img)
{
    auto it = imagePixels.find(key);
    if(it == imagePixels.end())
    {
        Color* pixels = LoadImageColors(img);
        it = imagePixels.emplace(key, pixels).first;
    }

    return it->second;
}


// Unloading
void AssetManager::unloadAssets()
{
    for(auto& pair : textures) UnloadTexture(pair.second);
    textures.clear();

    for(auto& pair : fonts) UnloadFont(pair.second);
    fonts.clear();

    for(auto& pair : sounds) UnloadSound(pair.second);
    sounds.clear();

    for(auto& pair : music) UnloadMusicStream(pair.second);
    music.clear();

    for(auto& pair : model) UnloadModel(pair.second);
    model.clear();

    for(auto& pair : image) UnloadImage(pair.second);
    image.clear();

    for(auto& pair : imagePixels) UnloadImageColors(pair.second);
    imagePixels.clear();

    unloaded = true;
}

AssetManager::~AssetManager()
{
    printf("AM destructor called\n");
    if(!unloaded) unloadAssets();
    printf("after AM destructor\n");
}


// Safe Unloads
void AssetManager::unloadTexture(const std::string& path)
{
    auto it = textures.find(path);
    if(it == textures.end()) return;
    UnloadTexture(it->second);
    textures.erase(it);
}

void AssetManager::unloadFont(const std::string& path)
{
    auto it = fonts.find(path);
    if(it == fonts.end()) return;
    UnloadFont(it->second);
    fonts.erase(it);
}

void AssetManager::unloadFontEx(const std::string& path, int fontSize)
{
    std::string key = path + "@" + std::to_string(fontSize);
    auto it = fonts.find(key);
    if(it == fonts.end()) return;
    UnloadFont(it->second);
    fonts.erase(it);
}

void AssetManager::unloadSound(const std::string& path)
{
    auto it = sounds.find(path);
    if(it == sounds.end()) return;
    UnloadSound(it->second);
    sounds.erase(it);
}

void AssetManager::unloadMusic(const std::string& path)
{
    auto it = music.find(path);
    if(it == music.end()) return;
    UnloadMusicStream(it->second);
    music.erase(it);
}

void AssetManager::unloadModel(const std::string& path)
{
    auto it = model.find(path);
    if(it == model.end()) return;
    UnloadModel(it->second);
    model.erase(it);
}

void AssetManager::unloadImage(const std::string& path)
{
    auto it = image.find(path);
    if(it == image.end()) return;
    UnloadImage(it->second);
    image.erase(it);
}

void AssetManager::unloadImagePixels(const std::string& path)
{
    auto it = imagePixels.find(path);
    if(it == imagePixels.end()) return;
    UnloadImageColors(it->second);
    imagePixels.erase(it);
}

// unload function overloading
void AssetManager::unloadImage(const Image* img)
{
    if(!img) return;
    for(auto it = image.begin(); it != image.end(); ++it)
    {
        if(&it->second == img)
        {
            UnloadImage(it->second);
            image.erase(it);
            return;
        }
    }
}
