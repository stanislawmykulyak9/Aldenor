#pragma once
#include "Character.h"
#include "Player.h"
#include <vector>

class Orc : public Character {
public:
    Orc(
        const char* idleTexturePath,
        const char* attackTexturePath,
        Vector2 startPos,
        float scale = 4.0f
    );

    void TakeDamage(int amount) override;
    void UpdateAI(float dt, Player& player, const std::vector<Rectangle>& colliders);
    void Reset();
    void Draw() const override;
    Rectangle GetCollider() const override;
    float GetSortY() const override;
    void Unload() override;

    float GetAggroRange() const { return aggroRange; }
    Rectangle GetAttackHitbox() const;
    bool IsAttackHitboxActive() const;

private:
    Texture2D idleTexture = { 0 };
    Texture2D attackTexture = { 0 };

    Vector2 spawnPos = { 0.0f, 0.0f };
    float width = 128.0f;
    float height = 128.0f;

    int dir = 0; // 0=Dol, 1=Gora, 2=Lewo, 3=Prawo
    int currentFrame = 0;
    float animTimer = 0.0f;
    float deathTimer = 0.0f;

    float aggroRange = 250.0f;
    float leashRange = 420.0f;
    float attackRange = 76.0f;
    int attackDamage = 15;
    float attackCooldown = 0.0f;
    bool hasDealtDamageThisSwing = false;

    void UpdateFacing(Vector2 delta);
    void StartAttack();
};