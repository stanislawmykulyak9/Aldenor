#pragma once
#include "raylib.h"
#include "Entity.h"
#include <vector>

struct Room;


enum class DoorSide {
    North,
    South,
    West,
    East
};

enum class DoorState {
    Locked,
    Closed, 
    Open
};

struct Door {

    Rectangle trigger;             
    Room* targetRoom = nullptr;    
    Vector2 spawnPos = { 0, 0 };   

    bool requireKey = false;   
    Rectangle opening = { 0.0f,0.0f,0.0f,0.0f };

    DoorState state = DoorState::Closed;    
    DoorSide side = DoorSide::North;
};

struct Room {
    std::vector<std::vector<int>> floorMap;
    Texture2D backWall = { 0 };
    float backWallY = 0.0f;
    std::vector<Rectangle> wallColliders;
    std::vector<Entity*> objects;
    std::vector<Door> doors;
    Vector2 worldOrigin = { 0.0f, 0.0f };

    float GetWidth(int tileSize) const {
        return floorMap.empty() ? 0.0f : (float)(floorMap[0].size() * tileSize);
    }

    float GetHeight(int tileSize) const {
        return (float)(floorMap.size() * tileSize);
    }

    void Update(float dt) {
        for (Entity* obj : objects){
            if (obj && obj->active) {
                obj->Update(dt);
            }
        }
    }

    std::vector<Rectangle> GetColliders() const {
        std::vector<Rectangle> result;

        for (const Rectangle& wall : wallColliders) {
            result.push_back({
                worldOrigin.x + wall.x,
                worldOrigin.y + wall.y,
                wall.width,
                wall.height
                });
        }

        for (const Door& door : doors) {
            if (door.state != DoorState::Open && door.opening.width > 0 && door.opening.height > 0) {
                result.push_back({
                    worldOrigin.x + door.opening.x,
                    worldOrigin.y + door.opening.y,
                    door.opening.width,
                    door.opening.height
                    });
            }
        }

        for (const Entity* obj : objects) {
            if (obj && obj->active && obj->hasCollision) {
                result.push_back(obj->GetCollider());
            }
        }
        return result;
    }

    void CollectEntities(std::vector<Entity*>& outList) const {
        for (Entity* obj : objects) {
            if (obj && obj->active) outList.push_back(obj);
        }
    }

    void Unload() {
        if (backWall.id > 0) UnloadTexture(backWall);
        for (Entity* obj : objects) {
            if (obj) obj->Unload();
        }
    }
};