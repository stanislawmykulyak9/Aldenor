#pragma once
#include "raylib.h"

enum class EntityState {
    Idle,
    Move,
    Chase,
    Attack,
    Hurt,
    Dead
};

class Entity {
public:
    Vector2 position = { 0, 0 };
    Rectangle collider = { 0.0f, 0.0f, 0.0f, 0.0f };
    EntityState state = EntityState::Idle;
    bool hasCollision = false;
    bool active = true;

    virtual ~Entity() = default;
    virtual void Update(float dt) {}
    virtual void Draw() const = 0;
    virtual float GetSortY() const = 0;
    virtual Rectangle GetCollider() const { return collider; }
    virtual void Unload() {}
};