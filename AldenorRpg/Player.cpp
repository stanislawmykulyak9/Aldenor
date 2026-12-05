#include "Player.h"
#include "Utils.h"
#include <raymath.h>
#include <algorithm>
#include <cmath>

namespace {
    float NormalizeAngleDeg(float angle) {
        while (angle > 180.0f) angle -= 360.0f;
        while (angle < -180.0f) angle += 360.0f;
        return angle;
    }
}

Player::Player(
    const std::string& texturePath,
    Vector2 startPos,
    float scale,
    const std::string& slashTexturePath,
    const std::string& attackTexturePath
) {
    position = startPos;
    spritesheet = LoadGameTexture(texturePath);
    SetTextureFilter(spritesheet, TEXTURE_FILTER_POINT);

    if (FileExists(slashTexturePath.c_str())) {
        slashTexture = LoadGameTexture(slashTexturePath);
        SetTextureFilter(slashTexture, TEXTURE_FILTER_POINT);
    }

    if (FileExists(attackTexturePath.c_str())) {
        attackSpritesheet = LoadGameTexture(attackTexturePath);
        SetTextureFilter(attackSpritesheet, TEXTURE_FILTER_POINT);
    }

    frameWidth = spritesheet.width / 6.0f;
    frameHeight = spritesheet.height / 4.0f;
    width = frameWidth * scale;
    height = frameHeight * scale;
}

Rectangle Player::GetCollider() const {
    return { position.x + width * 0.28f, position.y + height - 22.0f, width * 0.44f, 22.0f };
}

void Player::Reset(Vector2 startPos) {
    position = startPos;
    ResetHealth();
    inventory = Inventory{};
    coinCount = 0;
    xp = 0;
    currentColumn = 0;
    dir = 2;
    frameCounter = 0.0f;
    attackFrame = 0;
    attackTimer = 0.0f;
    attackCooldown = 0.0f;
    attackAngle = 90.0f;
    hitThisSwing.clear();
}

Vector2 Player::GetSlashOrigin() const {
    Rectangle col = GetCollider();
    return { col.x + col.width * 0.5f, col.y - 40.0f };
}

void Player::StartAttack(Vector2 mouseWorldPos) {
    Vector2 origin = GetSlashOrigin();
    Vector2 toMouse = Vector2Subtract(mouseWorldPos, origin);

    if (Vector2LengthSqr(toMouse) > 0.001f) {
        attackAngle = atan2f(toMouse.y, toMouse.x) * RAD2DEG;
    }

    if (fabsf(toMouse.x) > fabsf(toMouse.y)) {
        dir = (toMouse.x < 0.0f) ? 3 : 1; // 3=Lewo, 1=Prawo
    }
    else {
        dir = (toMouse.y < 0.0f) ? 0 : 2; // 0=Gora, 2=Dol
    }

    state = EntityState::Attack;
    attackFrame = 0;
    attackTimer = 0.0f;
    hitThisSwing.clear();
}

Rectangle Player::GetAttackHitbox() const {
    Vector2 origin = GetSlashOrigin();
    float rad = attackAngle * DEG2RAD;
    Vector2 tip = { origin.x + cosf(rad) * 48.0f, origin.y + sinf(rad) * 48.0f };
    float box = 68.0f;
    return { tip.x - box * 0.5f, tip.y - box * 0.5f, box, box };
}

bool Player::IsAttackHitboxActive() const {
    return state == EntityState::Attack && (attackFrame == 1 || attackFrame == 2);
}

bool Player::CheckSlashHit(const Rectangle& enemyCollider) const {
    Vector2 origin = GetSlashOrigin();
    const float reach = 82.0f;

    Vector2 samplePoints[5] = {
        { enemyCollider.x + enemyCollider.width * 0.5f, enemyCollider.y + enemyCollider.height * 0.5f },
        { enemyCollider.x, enemyCollider.y },
        { enemyCollider.x + enemyCollider.width, enemyCollider.y },
        { enemyCollider.x, enemyCollider.y + enemyCollider.height },
        { enemyCollider.x + enemyCollider.width, enemyCollider.y + enemyCollider.height }
    };

    for (const Vector2& pt : samplePoints) {
        Vector2 diff = Vector2Subtract(pt, origin);
        float dist = Vector2Length(diff);
        if (dist > reach) continue;

        float angleToPoint = atan2f(diff.y, diff.x) * RAD2DEG;
        float deltaAngle = fabsf(NormalizeAngleDeg(angleToPoint - attackAngle));
        if (deltaAngle <= 68.0f) {
            return true;
        }
    }
    return false;
}

void Player::Update(
    float dt,
    const std::vector<Rectangle>& colliders,
    std::vector<Character*>& enemies,
    Vector2 mouseWorldPos
) {
    if (hurtTimer > 0.0f) {
        hurtTimer -= dt;
        if (hurtTimer < 0.0f) hurtTimer = 0.0f;
    }

    if (attackCooldown > 0.0f) {
        attackCooldown -= dt;
        if (attackCooldown < 0.0f) attackCooldown = 0.0f;
    }

    if (IsDead()) {
        currentColumn = 0;
        return;
    }

    // 1. Trwajacy atak w 360° pod katem kursora
    if (state == EntityState::Attack) {
        attackTimer += dt;
        const float frameDuration = 0.065f;

        if (attackFrame <= 1) {
            float rad = attackAngle * DEG2RAD;
            float lungeSpeed = 95.0f;

            float oldX = position.x;
            position.x += cosf(rad) * lungeSpeed * dt;
            for (const auto& col : colliders)
                if (CheckCollisionRecs(GetCollider(), col)) position.x = oldX;

            float oldY = position.y;
            position.y += sinf(rad) * lungeSpeed * dt;
            for (const auto& col : colliders)
                if (CheckCollisionRecs(GetCollider(), col)) position.y = oldY;
        }

        if (attackTimer >= frameDuration) {
            attackTimer -= frameDuration;
            attackFrame++;

            if (attackFrame >= 4) {
                attackFrame = 0;
                attackCooldown = 0.18f;
                state = EntityState::Idle;
                currentColumn = 0;
                return;
            }
        }

        if (IsAttackHitboxActive()) {
            for (Character* enemy : enemies) {
                if (!enemy || !enemy->active || enemy->IsDead()) continue;

                bool alreadyHit = std::find(hitThisSwing.begin(), hitThisSwing.end(), enemy) != hitThisSwing.end();
                if (!alreadyHit && CheckSlashHit(enemy->GetCollider())) {
                    enemy->TakeDamage(attackDamage);
                    hitThisSwing.push_back(enemy);
                }
            }
        }
        return;
    }

    // 2. Wyzwolenie ataku (LPM)
    if (attackCooldown <= 0.0f && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        StartAttack(mouseWorldPos);
        return;
    }

    // 3. Ruch WSAD
    Vector2 move = { 0, 0 };
    if (IsKeyDown(KEY_W)) { move.y -= 1; dir = 0; }
    if (IsKeyDown(KEY_S)) { move.y += 1; dir = 2; }
    if (IsKeyDown(KEY_A)) { move.x -= 1; dir = 3; }
    if (IsKeyDown(KEY_D)) { move.x += 1; dir = 1; }

    if (move.x != 0 || move.y != 0) {
        state = EntityState::Move;
        move = Vector2Normalize(move);

        float oldX = position.x;
        position.x += move.x * speed * dt;
        for (const auto& col : colliders)
            if (CheckCollisionRecs(GetCollider(), col)) position.x = oldX;

        float oldY = position.y;
        position.y += move.y * speed * dt;
        for (const auto& col : colliders)
            if (CheckCollisionRecs(GetCollider(), col)) position.y = oldY;

        frameCounter += dt * 10.0f;
        if (frameCounter >= 1.0f) {
            currentColumn++;
            if (currentColumn >= 6) currentColumn = 1;
            frameCounter = 0.0f;
        }
    }
    else {
        state = EntityState::Idle;
        currentColumn = 0;
    }
}

void Player::DrawCustomSlash() const {
    if (slashTexture.id <= 0) return;

    Vector2 origin = GetSlashOrigin();
    float frameW = slashTexture.width / 4.0f;
    float frameH = (float)slashTexture.height;

    int frameIndex = std::clamp(attackFrame, 0, 3);
    const float forwardOffset = 38.0f;

    float rad = attackAngle * DEG2RAD;
    Vector2 drawPos = {
        origin.x + cosf(rad) * forwardOffset,
        origin.y + sinf(rad) * forwardOffset
    };

    const float scale = 4.0f;
    float dstW = frameW * scale;
    float dstH = frameH * scale;

    Rectangle src = { frameIndex * frameW, 0.0f, frameW, frameH };
    Rectangle dst = { drawPos.x, drawPos.y, dstW, dstH };
    Vector2 pivot = { dstW * 0.5f, dstH * 0.5f };

    DrawTexturePro(slashTexture, src, dst, pivot, attackAngle + 90.0f, Color{ 240, 245, 255, 245 });
}

void Player::Draw() const {
    Color tint = (hurtTimer > 0.0f) ? Color{ 255, 110, 110, 255 } : WHITE;

    if (state == EntityState::Attack && attackSpritesheet.id > 0) {
        float atkFrameW = attackSpritesheet.width / 4.0f;
        float atkFrameH = attackSpritesheet.height / 4.0f;
        Rectangle src = { attackFrame * atkFrameW, dir * atkFrameH, atkFrameW, atkFrameH };
        Rectangle dst = { position.x, position.y, width, height };
        DrawTexturePro(attackSpritesheet, src, dst, { 0, 0 }, 0, tint);
        DrawCustomSlash();
        return;
    }

    int colToDraw = (state == EntityState::Attack) ? 1 : currentColumn;
    float bobY = 0.0f;
    if (state == EntityState::Attack) {
        bobY = (attackFrame == 1 || attackFrame == 2) ? -3.0f : 1.0f;
    }

    Rectangle src = { colToDraw * frameWidth, dir * frameHeight, frameWidth, frameHeight };
    Rectangle dst = { position.x, position.y + bobY, width, height };
    DrawTexturePro(spritesheet, src, dst, { 0, 0 }, 0, tint);

    if (state == EntityState::Attack) {
        DrawCustomSlash();
    }
}

void Player::Unload() {
    if (spritesheet.id > 0) {
        UnloadTexture(spritesheet);
        spritesheet = { 0 };
    }
    if (slashTexture.id > 0) {
        UnloadTexture(slashTexture);
        slashTexture = { 0 };
    }
    if (attackSpritesheet.id > 0) {
        UnloadTexture(attackSpritesheet);
        attackSpritesheet = { 0 };
    }
}