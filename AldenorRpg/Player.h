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
        float scale = 3.0f,
        const std::string& slashTexturePath = "assets/attack-smudge.png",
        const std::string& attackTexturePath = "assets/player_attack.png"
    );

    void Update(
        float dt,
        const std::vector<Rectangle>& colliders,
        std::vector<Character*>& enemies,
        Vector2 mouseWorldPos
    );
    void Draw() const override;
    void Unload() override;
    void Reset(Vector2 startPos);

    Rectangle GetCollider() const override;
    float GetSortY() const override {
        return position.y + height;
    }

    Rectangle GetAttackHitbox() const;
    bool IsAttackHitboxActive() const;

private:
    Texture2D spritesheet = { 0 };
    Texture2D slashTexture = { 0 };
    Texture2D attackSpritesheet = { 0 };
    float frameWidth = 0.0f;
    float frameHeight = 0.0f;
    float width = 0.0f;
    float height = 0.0f;

    float frameCounter = 0.0f;
    int currentColumn = 0;
    int dir = 2; // 0=Gora, 1=Prawo, 2=Dol, 3=Lewo

    // Parametry walki i smugi ciecia
    int attackDamage = 25;
    int attackFrame = 0;
    float attackTimer = 0.0f;
    float attackCooldown = 0.0f;
    float attackAngle = 90.0f;
    std::vector<Character*> hitThisSwing;

    void StartAttack(Vector2 mouseWorldPos);
    Vector2 GetSlashOrigin() const;
    bool CheckSlashHit(const Rectangle& enemyCollider) const;
    void DrawCustomSlash() const;
};