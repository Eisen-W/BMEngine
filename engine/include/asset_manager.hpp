#pragma once
#include<raylib.h>
#include<string>
#include<unordered_map>
#include <vector>

#ifdef USE_RAYMEDIA
#include "raymedia.h"
#endif
#include "raymedia/raymedia.h"

class AssetManager{
    private: 
        std::unordered_map<std::string, Texture2D> textures;
        std::unordered_map<std::string, Font> fonts;
        std::unordered_map<std::string, Sound> sounds;
        std::unordered_map<std::string, Music> music;
        std::unordered_map<std::string, Model> model;
        std::unordered_map<std::string, Image> image;
        std::unordered_map<std::string, Color*> imagePixels;

        #ifdef USE_RAYMEDIA
        std::unordered_map<std::string, MediaStream> media;
        #endif

        bool unloaded = false;

    public: 
        ~AssetManager();

        Texture2D&  getTexture(const std::string& path);    
        Font&       getFont(const std::string& path);
        Font&       getFontEx(const std::string& path, int FontSize, std::vector<int> codepoints);
        Sound&      getSound(const std::string& path);
        Music&      getMusic(const std::string& path);
        Model&      getModel(const std::string& path);
        Image&      getImage(const std::string& path);
        Color*      getImagePixels(const std::string& path);

        #ifdef USE_RAYMEDIA
        MediaStream& getMedia(const std::string& path);
        #endif
  
        // function overloading
        Texture2D&  getTexture(const std::string& key, const Image& img);
        Color* getImagePixels(const std::string& key, const Image& img);

        void unloadAssets();

        // safe unloads to remove texture from unordered map and gpu
        void    unloadTexture(const std::string& path);    
        void    unloadFont(const std::string& path);
        void    unloadFontEx(const std::string& path, int fontSize);
        void    unloadSound(const std::string& path);
        void    unloadMusic(const std::string& path);
        void    unloadModel(const std::string& path);
        void    unloadImage(const std::string& path);
        void    unloadImagePixels(const std::string& path);
        
        // unload function overloading
        void unloadImage(const Image* img);
        // will add more later on
};