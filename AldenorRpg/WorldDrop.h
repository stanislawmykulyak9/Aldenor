#pragma once
#include "raylib.h"
#include "Entity.h"
#include "Inventory.h"
#include "Utils.h"
#include <cmath>

class WorldDrop : public Entity {
public:
    Item item;
    int goldAmount = 0;
    Texture2D texture = { 0 };
    float size = 40.0f;
    float bobTimer = 0.0f;

    WorldDrop(
        Vector2 dropPos,
        const Item& dropItem,
        int gold = 0,
        const char* texturePath = ""
    ) {
        position = dropPos;
        item = dropItem;
        goldAmount = gold;
        hasCollision = false;

        if (texturePath && texturePath[0] != '\0' && FileExists(texturePath)) {
            texture = LoadGameTexture(texturePath);
        }
    }

    void Update(float dt) override {
        if (!active) return;
        bobTimer += dt * 4.0f;
    }

    void Draw() const override {
        if (!active) return;

        float bobOffset = sinf(bobTimer) * 4.0f;
        float cx = position.x + size * 0.5f;
        float footY = position.y + size;

        // Cien kontaktowy na podlodze
        DrawEllipse((int)cx, (int)footY, 12, 5, Fade(BLACK, 0.35f));

        if (texture.id > 0) {
            Rectangle src = { 0.0f, 0.0f, (float)texture.width, (float)texture.height };
            Rectangle dst = { position.x, position.y + bobOffset, size, size };
            DrawTexturePro(texture, src, dst, { 0.0f, 0.0f }, 0.0f, WHITE);
        }
        else {
            // Zastepczy pikselowy klucz (do czasu narysowania assets/key.png)
            float y = position.y + 8.0f + bobOffset;
            Color goldDark = Color{ 158, 107, 30, 255 };
            Color goldLight = Color{ 245, 201, 76, 255 };

            DrawRectangle((int)(cx - 7), (int)y, 14, 14, goldDark);
            DrawRectangle((int)(cx - 5), (int)(y + 2), 10, 10, goldLight);
            DrawRectangle((int)(cx - 2), (int)(y + 5), 4, 4, Color{ 24, 27, 36, 255 });
            DrawRectangle((int)(cx - 2), (int)(y + 14), 4, 14, goldLight);
            DrawRectangle((int)(cx + 2), (int)(y + 20), 5, 3, goldLight);
            DrawRectangle((int)(cx + 2), (int)(y + 25), 5, 3, goldLight);
        }
    }

    float GetSortY() const override {
        return position.y + size;
    }

    Rectangle GetPickupZone() const {
        return { position.x - 24.0f, position.y - 24.0f, size + 48.0f, size + 48.0f };
    }

    void Unload() override {
        if (texture.id > 0) {
            UnloadTexture(texture);
            texture = { 0 };
        }
    }
};