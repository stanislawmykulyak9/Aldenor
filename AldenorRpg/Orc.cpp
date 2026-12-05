#include "Orc.h"
#include "Utils.h"
#include <raymath.h>
#include <algorithm>
#include <cmath>

Orc::Orc(
    const char* idleTexturePath,
    const char* attackTexturePath,
    Vector2 startPos,
    float scale
) {
    position = startPos;
    spawnPos = startPos;

    idleTexture = LoadGameTexture(idleTexturePath);
    attackTexture = LoadGameTexture(attackTexturePath);

    float frameW = (idleTexture.id > 0) ? (idleTexture.width / 4.0f) : 48.0f;
    float frameH = (idleTexture.id > 0) ? (idleTexture.height / 4.0f) : 48.0f;
    width = frameW * scale;
    height = frameH * scale;

    speed = 115.0f;
    maxHp = 80;
    hp = 80;
    hasCollision = true;
    state = EntityState::Idle;
}

void Orc::TakeDamage(int amount) {
    Character::TakeDamage(amount);
    if (!IsDead() && state == EntityState::Idle) {
        state = EntityState::Chase;
    }
}

void Orc::Reset() {
    position = spawnPos;
    ResetHealth();
    active = true;
    hasCollision = true;
    dir = 0;
    currentFrame = 0;
    animTimer = 0.0f;
    deathTimer = 0.0f;
    attackCooldown = 0.0f;
    hasDealtDamageThisSwing = false;
}

Rectangle Orc::GetCollider() const {
    return {
        position.x + width * 0.36f,
        position.y + height * 0.54f,
        width * 0.28f,
        height * 0.22f
    };
}

float Orc::GetSortY() const {
    return position.y + height * 0.76f;
}

void Orc::UpdateFacing(Vector2 delta) {
    if (fabsf(delta.x) > fabsf(delta.y)) {
        dir = (delta.x < 0.0f) ? 2 : 3;
    }
    else {
        dir = (delta.y < 0.0f) ? 1 : 0;
    }
}

void Orc::StartAttack() {
    state = EntityState::Attack;
    currentFrame = 0;
    animTimer = 0.0f;
    hasDealtDamageThisSwing = false;
}

Rectangle Orc::GetAttackHitbox() const {
    Rectangle col = GetCollider();
    Vector2 center = { col.x + col.width * 0.5f, col.y + col.height * 0.5f };
    float reach = 52.0f;
    float boxSize = 64.0f;

    switch (dir) {
    case 0: return { center.x - boxSize * 0.5f, center.y + 6.0f, boxSize, reach };
    case 1: return { center.x - boxSize * 0.5f, center.y - reach - 6.0f, boxSize, reach };
    case 2: return { center.x - reach - 6.0f, center.y - boxSize * 0.5f, reach, boxSize };
    case 3: return { center.x + 6.0f, center.y - boxSize * 0.5f, reach, boxSize };
    default: return { center.x, center.y, boxSize, boxSize };
    }
}

bool Orc::IsAttackHitboxActive() const {
    return state == EntityState::Attack && (currentFrame == 3 || currentFrame == 4);
}

void Orc::UpdateAI(float dt, Player& player, const std::vector<Rectangle>& colliders) {
    if (!active) return;

    if (IsDead()) {
        deathTimer += dt;
        if (deathTimer >= 1.2f) {
            active = false;
        }
        return;
    }

    if (hurtTimer > 0.0f) {
        hurtTimer -= dt;
        if (hurtTimer < 0.0f) hurtTimer = 0.0f;
    }

    if (attackCooldown > 0.0f) {
        attackCooldown -= dt;
        if (attackCooldown < 0.0f) attackCooldown = 0.0f;
    }

    Rectangle myCol = GetCollider();
    Rectangle pCol = player.GetCollider();
    Vector2 myCenter = { myCol.x + myCol.width * 0.5f, myCol.y + myCol.height * 0.5f };
    Vector2 pCenter = { pCol.x + pCol.width * 0.5f, pCol.y + pCol.height * 0.5f };

    Vector2 toPlayer = Vector2Subtract(pCenter, myCenter);
    float distToPlayer = Vector2Length(toPlayer);
    float distFromSpawn = Vector2Distance(position, spawnPos);

    if (state == EntityState::Attack) {
        animTimer += dt;
        const float attackFrameDuration = 0.085f;

        if (animTimer >= attackFrameDuration) {
            animTimer -= attackFrameDuration;
            currentFrame++;

            if (currentFrame >= 8) {
                currentFrame = 0;
                attackCooldown = 0.55f;
                state = EntityState::Chase;
                return;
            }
        }

        if (IsAttackHitboxActive() && !hasDealtDamageThisSwing && !player.IsDead()) {
            if (CheckCollisionRecs(GetAttackHitbox(), pCol)) {
                player.TakeDamage(attackDamage);
                hasDealtDamageThisSwing = true;
            }
        }
        return;
    }

    if (player.IsDead()) {
        state = EntityState::Idle;
    }

    if (state == EntityState::Idle) {
        if (!player.IsDead() && distToPlayer <= aggroRange) {
            state = EntityState::Chase;
            currentFrame = 0;
            animTimer = 0.0f;
        }
        else {
            animTimer += dt;
            if (animTimer >= 0.22f) {
                animTimer -= 0.22f;
                currentFrame = (currentFrame + 1) % 4;
            }
        }
        return;
    }

    if (state == EntityState::Chase) {
        if (distToPlayer > leashRange || distFromSpawn > leashRange + 120.0f) {
            state = EntityState::Idle;
            currentFrame = 0;
            animTimer = 0.0f;
            return;
        }

        UpdateFacing(toPlayer);

        if (distToPlayer <= attackRange) {
            if (attackCooldown <= 0.0f) {
                StartAttack();
            }
            else {
                animTimer += dt;
                if (animTimer >= 0.20f) {
                    animTimer -= 0.20f;
                    currentFrame = (currentFrame + 1) % 4;
                }
            }
            return;
        }

        Vector2 moveDir = Vector2Normalize(toPlayer);

        float oldX = position.x;
        position.x += moveDir.x * speed * dt;
        Rectangle newColX = GetCollider();
        for (const Rectangle& col : colliders) {
            if (fabsf(col.x - myCol.x) < 0.1f && fabsf(col.y - myCol.y) < 0.1f) continue;
            if (CheckCollisionRecs(newColX, col)) {
                position.x = oldX;
                break;
            }
        }

        float oldY = position.y;
        position.y += moveDir.y * speed * dt;
        Rectangle newColY = GetCollider();
        for (const Rectangle& col : colliders) {
            if (fabsf(col.x - myCol.x) < 0.1f && fabsf(col.y - myCol.y) < 0.1f) continue;
            if (CheckCollisionRecs(newColY, col)) {
                position.y = oldY;
                break;
            }
        }

        animTimer += dt;
        if (animTimer >= 0.12f) {
            animTimer -= 0.12f;
            currentFrame = (currentFrame + 1) % 4;
        }
    }
}

void Orc::Draw() const {
    if (!active) return;

    const Texture2D& tex = (state == EntityState::Attack) ? attackTexture : idleTexture;
    if (tex.id == 0) return;

    int cols = (state == EntityState::Attack) ? 8 : 4;
    float frameW = (float)tex.width / (float)cols;
    float frameH = (float)tex.height / 4.0f;
    Rectangle src = { currentFrame * frameW, dir * frameH, frameW, frameH };

    if (IsDead()) {
        float alpha = std::max(0.0f, 1.0f - (deathTimer / 1.2f));
        Rectangle dst = { position.x + width * 0.5f, position.y + height * 0.65f, width, height };
        DrawTexturePro(tex, src, dst, { width * 0.5f, height * 0.5f }, 90.0f, Fade(GRAY, alpha));
        return;
    }

    Rectangle dst = { position.x, position.y, width, height };
    Color tint = (hurtTimer > 0.0f) ? Color{ 255, 110, 110, 255 } : WHITE;
    DrawTexturePro(tex, src, dst, { 0.0f, 0.0f }, 0.0f, tint);

    if (hp < maxHp) {
        int barW = 56;
        int barH = 6;
        int bx = (int)(position.x + (width - barW) * 0.5f);
        int by = (int)(position.y + 18.0f);
        float ratio = (float)hp / (float)maxHp;

        DrawRectangle(bx - 1, by - 1, barW + 2, barH + 2, Color{ 16, 18, 24, 220 });
        DrawRectangle(bx, by, (int)(barW * ratio), barH, Color{ 184, 50, 50, 255 });
    }
}

void Orc::Unload() {
    if (idleTexture.id > 0) {
        UnloadTexture(idleTexture);
        idleTexture = { 0 };
    }
    if (attackTexture.id > 0) {
        UnloadTexture(attackTexture);
        attackTexture = { 0 };
    }
}