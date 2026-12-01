#include "raylib.h"
#include "Player.h"
#include "WorldObject.h"
#include "Room.h"
#include "Utils.h"
#include "QuestManager.h"
#include "QuestData.h"
#include <vector>
#include <algorithm>
#include <cmath>

int main() {
    InitWindow(1920, 1080, "Aldenor RPG");
    SetTargetFPS(60);

    InitAudioDevice();

    Music backgroundMusic = LoadMusicStream("assets/The_Bards_Tale.mp3");
    SetMusicVolume(backgroundMusic, 0.35f);
    PlayMusicStream(backgroundMusic);

    const int TILE_SIZE = 64;
    Texture2D woodTile = LoadGameTexture("assets/wooden-floor-tile.png", TILE_SIZE, TILE_SIZE);
    Texture2D stoneTile = LoadGameTexture("assets/cobblestone-tile.png", TILE_SIZE, TILE_SIZE);

    const int sideWallW = 28;
    const int bottomWallH = 28;

    Texture2D sideWall = LoadGameTexture("assets/side-wall.png", sideWallW, 512);

    auto LoadRepeatingTexture = [](const char* path) {
        Texture2D tex = LoadTexture(path);
        SetTextureFilter(tex, TEXTURE_FILTER_POINT);
        SetTextureWrap(tex, TEXTURE_WRAP_REPEAT);
        return tex;
        };

    Texture2D topWall = LoadRepeatingTexture("assets/top-off-the-wall.png");
    float topWallH = (topWall.id > 0) ? (topWall.height * 4.0f) : 28.0f;

    Texture2D doorTex = LoadTexture("assets/door.png");
    SetTextureFilter(doorTex, TEXTURE_FILTER_POINT);
    float doorW = (doorTex.id > 0) ? (doorTex.width * 4.0f) : 96.0f;
    float doorH = (doorTex.id > 0) ? (doorTex.height * 4.0f) : 112.0f;

    Player player("assets/spritesheet.png", { 110.0f, 200.0f });

    const int tableW = 160;
    const int tableH = 140;
    const int neckW = 44;
    const int neckH = 60;
    const float catW = 64;
    const float catH = 96;

    float tableX = (768.0f - tableW) / 2.0f;
    float tableY = 235.0f;
    float tableSortY = tableH - 6.0f;

    float neckX = tableX + (tableW * 0.55f);
    float neckY = tableY + (tableH * 0.25f);
    float neckSortY = (tableY + tableSortY) - neckY + 0.1f;

    float catX = tableX + 20.0f;
    float catY = tableY + 48.0f - catH;
    float catSortY = (tableY + tableSortY) - catY + 0.2f;
    
    
    WorldObject table(
        "assets/table.png",
        tableW, tableH,
        { tableX, tableY },
        tableSortY,
        { 0.0f, 35.0f, (float)tableW, (float)tableH - 35.0f }
    );

    WorldObject necklace("assets/necklace.png", neckW, neckH, { neckX, neckY }, neckSortY);
    WorldObject cat("assets/cat-spritesheet1.png", catW, catH, { catX, catY }, catSortY, { 0, 0, 0, 0 }, 20, 0.15f);

    Camera2D camera = { 0 };
    camera.target = { roundf(player.position.x + 20.0f), roundf(player.position.y + 20.0f) };
    camera.offset = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };
    camera.rotation = 0.0f;
    camera.zoom = 1.5f;

    QuestManager questManager;
    InitQuest(questManager);
    questManager.StartQuest(1, player);

    float startDoorX = 576.0f;
    float corridorDoorX = 96.0f;
    
    Room startRoom;
    startRoom.floorMap = {
        { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
        { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 }
    };
    startRoom.backWall = LoadRepeatingTexture("assets/sciana.png");
    startRoom.backWallY = 0.0f;
    startRoom.objects = { &table, &necklace, &cat };
    startRoom.wallColliders = {
        { 0.0f, 0.0f, startDoorX, 128.0f },
        { startDoorX + doorW, 0.0f, 768.0f - (startDoorX + doorW), 128.0f },
        { 0.0f, 0.0f, (float)sideWallW, 512.0f },                
        { 768.0f - sideWallW, 0.0f, (float)sideWallW, 512.0f },  
        { 0.0f, 512.0f, 768.0f, (float)bottomWallH }             
    };


    Room corridorRoom;
    corridorRoom.floorMap = {
        std::vector<int>(24, 1),
        { 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
        { 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
        { 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
        { 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
        { 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
        { 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
        std::vector<int>(24, 1)
    };
    corridorRoom.backWall = LoadRepeatingTexture("assets/sciana.png");
    corridorRoom.backWallY = 0.0f;
    float corridorW = corridorRoom.GetWidth(TILE_SIZE);
    corridorRoom.wallColliders = {
        { 0.0f, 0.0f, corridorDoorX, 128.0f },
        { corridorDoorX + doorW, 0.0f, corridorW - (corridorDoorX + doorW), 128.0f },
        { 0.0f, 0.0f, (float)sideWallW, 512.0f },                   
        { corridorW - sideWallW, 0.0f, (float)sideWallW, 512.0f },  
        { 0.0f, 512.0f, corridorW, (float)bottomWallH }             
    };

    
    startRoom.worldOrigin = { 0.0f, 0.0f };
    corridorRoom.worldOrigin = { startDoorX - corridorDoorX, 128.0f - 512.0f };

    startRoom.doors = {
        { { startDoorX, 128.0f, doorW, 20.0f }, &corridorRoom,
          { corridorDoorX + 28.0f, 165.0f }, false,
          { startDoorX, 0.0f, doorW, 128.0f } }
    };

    corridorRoom.doors = {
        { { corridorDoorX, 128.0f, doorW, 20.0f }, &startRoom,
          { startDoorX + 28.0f, 165.0f }, false,
          { corridorDoorX, 0.0f, doorW, 128.0f } }
    };

    Room* currentRoom = &startRoom;
    std::vector<Room*> worldRooms = { &corridorRoom, &startRoom };

    Rectangle interactZone = {
        table.collider.x - 25.0f,
        table.collider.y - 25.0f,
        table.collider.width + 50.0f,
        table.collider.height + 50.0f
    };

    bool debugMode = false;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        if (IsKeyPressed(KEY_F1)) debugMode = !debugMode;

        currentRoom->Update(dt);
        player.Update(dt, currentRoom->GetColliders());
        questManager.Update(dt);

        UpdateMusicStream(backgroundMusic);
        
        for (Door& door : currentRoom->doors) {
            Rectangle playerCollider = player.GetCollider();

            if (door.state == DoorState::Closed &&
                !door.requireKey &&
                IsKeyPressed(KEY_E) &&
                CheckCollisionRecs(playerCollider, door.trigger)) {
                door.state = DoorState::Opening;
            }

            playerCollider = player.GetCollider();
            bool crossedDoor =
                playerCollider.y + playerCollider.height < door.opening.y;

            if (door.openAmount > 0.0f && crossedDoor && door.targetRoom) {
                currentRoom = door.targetRoom;
                player.position = door.spawnPos;
                break;
            }
        }

        camera.target = { roundf(player.position.x + 20.0f), roundf(player.position.y + 20.0f) };

        bool canInteract = (currentRoom == &startRoom) && necklace.active && CheckCollisionRecs(player.GetCollider(), interactZone);
        if (canInteract && IsKeyPressed(KEY_E)) {
            necklace.active = false;

            Item amulet;
            amulet.id = "necklace";
            amulet.name = "Amulet";
            amulet.type = ItemType::Quest;
            amulet.isStackable = false;
            player.inventory.AddItem(amulet);

            questManager.TriggerEvent("pickup_necklace", player);
        }

        std::vector<Entity*> renderList;
        if (player.active) renderList.push_back(&player);
        currentRoom->CollectEntities(renderList);

        std::sort(renderList.begin(), renderList.end(), [](const Entity* a, const Entity* b) {
            return a->GetSortY() < b->GetSortY();
            });

        BeginDrawing();
        ClearBackground(BLACK);
        BeginMode2D(camera);

        float roomW = currentRoom->GetWidth(TILE_SIZE);
        float roomH = currentRoom->GetHeight(TILE_SIZE);
        float innerW = roomW - 2.0f * sideWallW;
        float scale = 4.0f;

        // 1. Podloga
        for (const Room* room : worldRooms) {
            for (int row = 0; row < (int)room->floorMap.size(); ++row) {
                for (int col = 0; col < (int)room->floorMap[row].size(); ++col) {
                    Texture2D tex = (room->floorMap[row][col] == 1) ? stoneTile : woodTile;

                    int x = (int)(room->worldOrigin.x + col * TILE_SIZE);
                    int y = (int)(room->worldOrigin.y + row * TILE_SIZE);
                    DrawTexture(tex, x, y, WHITE);
                }
            }
        }

        for (const Room* room : worldRooms) {
            const float drawRoomW = room->GetWidth(TILE_SIZE);
            const float originX = room->worldOrigin.x;
            const float wallY = room->worldOrigin.y + room->backWallY;
            const float backH = room->backWall.height * scale;

            const Door* northDoor = nullptr;
            for (const Door& door : room->doors) {
                if (door.side == DoorSide::North) {
                    northDoor = &door;
                    break;
                }
            }

            if (room->backWall.id > 0) {
                if (northDoor) {
                    const float leftW = northDoor->opening.x;
                    const float rightX = northDoor->opening.x + northDoor->opening.width;
                    const float rightW = drawRoomW - rightX;

                    if (leftW > 0.0f) {
                        Rectangle src = {
                            0.0f, 0.0f, leftW / scale,
                            (float)room->backWall.height
                        };
                        Rectangle dst = {
                            originX, wallY, leftW, backH
                        };
                        DrawTexturePro(room->backWall, src, dst, { 0.0f, 0.0f }, 0.0f, WHITE);
                    }

                    if (rightW > 0.0f) {
                        Rectangle src = {
                            rightX / scale, 0.0f, rightW / scale,
                            (float)room->backWall.height
                        };
                        Rectangle dst = {
                            originX + rightX, wallY, rightW, backH
                        };
                        DrawTexturePro(room->backWall, src, dst, { 0.0f, 0.0f }, 0.0f, WHITE);
                    }
                }
                else {
                    Rectangle src = {
                        0.0f, 0.0f, drawRoomW / scale,
                        (float)room->backWall.height
                    };
                    Rectangle dst = {
                        originX, wallY, drawRoomW, backH
                    };
                    DrawTexturePro(room->backWall, src, dst, { 0.0f, 0.0f }, 0.0f, WHITE);
                }
            }

            // Drzwi północne każdego obszaru
            for (const Door& door : room->doors) {
                if (door.side != DoorSide::North || doorTex.id <= 0) continue;

                const float visibleDoorW = door.trigger.width * (1.0f - door.openAmount);
                if (visibleDoorW <= 0.5f) continue;

                Rectangle srcDoor = {
                    0.0f, 0.0f, (float)doorTex.width, (float)doorTex.height
                };
                Rectangle dstDoor = {
                    originX + door.trigger.x,
                    room->worldOrigin.y + door.trigger.y - doorH,
                    visibleDoorW,
                    doorH
                };
                DrawTexturePro(doorTex, srcDoor, dstDoor, { 0.0f, 0.0f }, 0.0f, WHITE);
            }

            // Górny przekrój muru
            if (topWall.id > 0) {
                const float innerRoomW = drawRoomW - 2.0f * sideWallW;
                Rectangle srcTop = {
                    0.0f, 0.0f, innerRoomW / scale, (float)topWall.height
                };
                Rectangle dstTop = {
                    originX + sideWallW,
                    room->worldOrigin.y - topWallH,
                    innerRoomW,
                    topWallH
                };
                DrawTexturePro(topWall, srcTop, dstTop, { 0.0f, 0.0f }, 0.0f, WHITE);
            }
        }

        // Cienie kontaktowe pod stolem i butami postaci
        if (currentRoom == &startRoom) {
            Rectangle tableCol = table.GetCollider();

            DrawRectangle(
                (int)tableCol.x + 8,
                (int)tableCol.y + 12,
                (int)tableCol.width - 16,
                (int)tableCol.height - 16,
                Fade(BLACK, 0.25f)
            );
        }
        Rectangle pCol = player.GetCollider();
        DrawEllipse((int)(pCol.x + pCol.width * 0.5f), (int)(pCol.y + pCol.height - 2.0f), 18, 7, Fade(BLACK, 0.35f));

        // 3. Postac i meble (Y-Sort)
        for (const Entity* e : renderList) {
            if (e == &cat) {
                DrawEllipse((int)(catX + catW * 0.5f), (int)(catY + catH - 4.0f), 14, 5, Fade(BLACK, 0.35f));
            }
            e->Draw();
        }

        // 4. Boczne i dolna sciana (rysowane nad postacia)
        float totalFrameH = roomH + topWallH + bottomWallH;
        if (sideWall.id > 0) {
            Rectangle srcLeft = { 0.0f, 0.0f, (float)sideWall.width, (float)sideWall.height };
            Rectangle dstLeft = { 0.0f, -topWallH, (float)sideWallW, totalFrameH };
            DrawTexturePro(sideWall, srcLeft, dstLeft, { 0.0f, 0.0f }, 0.0f, WHITE);

            Rectangle srcRight = { 0.0f, 0.0f, -(float)sideWall.width, (float)sideWall.height };
            Rectangle dstRight = { roomW - sideWallW, -topWallH, (float)sideWallW, totalFrameH };
            DrawTexturePro(sideWall, srcRight, dstRight, { 0.0f, 0.0f }, 0.0f, WHITE);
        }

        // Dolny mur zamykajacy pokoj
        if (topWall.id > 0) {
            Rectangle srcBot = { 0.0f, 0.0f, innerW / scale, -(float)topWall.height };
            Rectangle dstBot = { (float)sideWallW, roomH, innerW, (float)bottomWallH };
            DrawTexturePro(topWall, srcBot, dstBot, { 0.0f, 0.0f }, 0.0f, WHITE);
            DrawRectangle(sideWallW, (int)roomH, (int)innerW, 4, Color{ 120, 118, 113, 255 });
        }

        // 5. Podglad debugowania pod F1
        if (debugMode) {
            for (const Rectangle& wallCol : currentRoom->wallColliders) {
                DrawRectangleLinesEx(wallCol, 2.0f, BLUE);
            }
            for (const Door& door : currentRoom->doors) {
                DrawRectangleLinesEx(door.trigger, 2.0f, GREEN);
            }
            for (const Entity* e : renderList) {
                if (e->hasCollision) DrawRectangleLinesEx(e->GetCollider(), 2.0f, RED);
                DrawLine(0, (int)e->GetSortY(), (int)roomW, (int)e->GetSortY(), YELLOW);
            }
        }

        EndMode2D();

        // 6. HUD zadan
        questManager.drawHUD();

        EndDrawing();
    }

    StopMusicStream(backgroundMusic);
    UnloadMusicStream(backgroundMusic);
    CloseAudioDevice();

    player.Unload();
    startRoom.Unload();
    corridorRoom.Unload();
    UnloadTexture(woodTile);
    UnloadTexture(stoneTile);
    UnloadTexture(sideWall);
    UnloadTexture(topWall);
    UnloadTexture(doorTex);
    CloseWindow();
    return 0;
}