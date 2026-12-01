#pragma once

#include "raylib.h"
#include "Character.h"
#include "Inventory.h"
#include <vector>
#include <string>

class Player : public Character {
public:
    int coinCount = 0;
    int xp = 0;
    Inventory inventory;

    Player(
        const std::string& texturePath,
        Vector2 startPos,
        float Scale = 3.0f
    );

    void Update(float dt, const std::vector<Rectangle>& colliders);
    void Draw() const override;
    void Unload();

    Rectangle GetCollider() const override;
    float GetSortY() const override {
        return position.y + height;
    }

private:
    Texture2D spritesheet;
    float frameWidth, frameHeight;
    float width, height;
    float frameCounter = 0.0f;
    int currentColumn = 0;
    int dir = 0;
};