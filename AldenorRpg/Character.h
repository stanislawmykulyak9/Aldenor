#pragma once
#include "Entity.h"
#include <algorithm>

class Character : public Entity {
public:
    virtual ~Character() = default;

    virtual void TakeDamage(int amount) {
        if (state == EntityState::Dead || hurtTimer > 0.0f || amount <= 0) return;

        hp = std::max(0, hp - amount);
        hurtTimer = invulnDuration;

        if (hp == 0) {
            state = EntityState::Dead;
            hasCollision = false;
        }
    }

    bool IsDead() const { return state == EntityState::Dead; }
    int GetHp() const { return hp; }
    int GetMaxHp() const { return maxHp; }

    void ResetHealth() {
        hp = maxHp;
        hurtTimer = 0.0f;
        state = EntityState::Idle;
    }

protected:
    float speed = 200.0f;
    int maxHp = 100;
    int hp = 100;
    float hurtTimer = 0.0f;
    float invulnDuration = 0.65f;
};