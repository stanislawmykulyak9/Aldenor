#pragma once
#include "raylib.h"
#include <string>

inline Texture2D LoadGameTexture(const std::string& path, int width = 0, int height = 0) {
    Image image = LoadImage(path.c_str());

    if (width > 0 && height > 0) {
        ImageResizeNN(&image, width, height);
    }

    Texture2D texture = LoadTextureFromImage(image);
    SetTextureFilter(texture, TEXTURE_FILTER_POINT);
    UnloadImage(image);
    return texture;
}