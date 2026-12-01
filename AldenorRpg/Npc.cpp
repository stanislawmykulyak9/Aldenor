#include "Npc.h"

Npc::Npc(
    const char* texturePath,
    Vector2 startPos,
    float drawWidth,
    float drawHeight,
    const std::string& npcName
) {
    position = startPos;
    width = drawWidth;
    height = drawHeight;
    name = npcName;

    texture = LoadTexture(texturePath);
    SetTextureFilter(texture, TEXTURE_FILTER_POINT);

    collider = {
        position.x + width * 0.25f,
        position.y + height * 0.65f,
        width * 0.5f,
        height * 0.35f
    };

    hasCollision = true;
}

void Npc::Draw() const {
    //If the npc isnt active or texture doesnt exist
    if (!active || texture.id == 0)return;

    Rectangle src = {
        0.0f,
        0.0f,
        static_cast<float>(texture.width),
        static_cast<float>(texture.height),
    };
    Rectangle dst = {
        position.x,
        position.y,
        width,
        height
    };

    DrawTexturePro(texture, src, dst, { 0.0f,0.0f }, 0, WHITE);
}

Rectangle Npc::GetCollider() const {
    return collider;
}

float Npc::GetSortY() const {
    return position.y + height;
}

void Npc::Unload() {
    if (texture.id > 0) {
        UnloadTexture(texture);
        texture = { 0 };
    }
}

const std::string& Npc::GetName() const {
    return name;
}