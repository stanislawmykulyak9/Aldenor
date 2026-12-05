#include "raylib.h"
#include "Player.h"
#include "Npc.h"
#include "Orc.h"
#include "WorldObject.h"
#include "WorldDrop.h"
#include "Room.h"
#include "Utils.h"
#include "QuestManager.h"
#include "QuestData.h"
#include "DialogueManager.h"
#include "DialogueData.h"
#include "InventoryUI.h"
#include <vector>
#include <algorithm>
#include <cmath>

int main() {
    InitWindow(1920, 1080, "Aldenor RPG");
    SetExitKey(KEY_NULL);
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

    Texture2D doorIconTex = LoadTexture("assets/key-icon.png");
    SetTextureFilter(doorIconTex, TEXTURE_FILTER_POINT);

    Player player("assets/spritesheet.png", { 110.0f, 200.0f });
    Npc villager("assets/bombert.png", { 215.0f, 140.0f }, 96.0f, 144.0f, "Mieszkaniec");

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

    DialogueManager dialogueManager;
    dialogueManager.LoadAssets("assets/dialogue-icons.png");
    InitDialogues(dialogueManager);

    InventoryUI inventoryUI;
    inventoryUI.LoadAssets();
    inventoryUI.LoadIcon("necklace", "assets/necklace.png");
    inventoryUI.LoadIcon("corridor_key", "assets/key.png");

    float startDoorX = 576.0f;
    float corridorDoorX = 64.0f;

    Room startRoom;
    startRoom.floorMap = {
        { 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1 },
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
    startRoom.objects = { &table, &necklace, &cat, &villager };
    startRoom.wallColliders = {
        { 0.0f, -topWallH, startDoorX, 128.0f + topWallH },
        { startDoorX + doorW, 100.0f, 768.0f - (startDoorX + doorW), 28.0f },
        { 0.0f, 0.0f, (float)sideWallW, 512.0f },
        { 768.0f - sideWallW, 100.0f, (float)sideWallW, 412.0f },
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
        { 1,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1 }
    };
    corridorRoom.backWall = LoadRepeatingTexture("assets/sciana.png");
    corridorRoom.backWallY = 0.0f;
    float corridorW = corridorRoom.GetWidth(TILE_SIZE);
    const float corridorExitX = 192.0f;
    corridorRoom.wallColliders = {
        { 0.0f, 0.0f, corridorExitX, 128.0f },
        { corridorExitX + doorW, 0.0f, corridorW - (corridorExitX + doorW), 128.0f },
        { 0.0f, 0.0f, (float)sideWallW, 512.0f },
        { corridorW - sideWallW, 0.0f, (float)sideWallW, 512.0f },
        { 0.0f, 512.0f, corridorDoorX, (float)bottomWallH },
        { corridorDoorX + doorW, 512.0f, corridorW - (corridorDoorX + doorW), (float)bottomWallH }
    };

    startRoom.worldOrigin = { 0.0f, 0.0f };
    corridorRoom.worldOrigin = { startDoorX - corridorDoorX, 128.0f - 512.0f };

    // Ork w pelnej skali 4x czekajacy w korytarzu
    Orc corridorOrc(
        "assets/orc_idle.png",
        "assets/orc_attack.png",
        { corridorRoom.worldOrigin.x + 540.0f, corridorRoom.worldOrigin.y + 190.0f },
        4.0f
    );
    corridorRoom.objects.push_back(&corridorOrc);

    startRoom.doors = {
        { { startDoorX, 128.0f, doorW, 20.0f }, &corridorRoom,
          { 0.0f, 0.0f }, false,
          { startDoorX, 0.0f, doorW, 128.0f } }
    };

    corridorRoom.doors = {
        { { corridorExitX, 128.0f, doorW, 20.0f }, nullptr,
          { 0.0f, 0.0f }, true,
          { corridorExitX, 0.0f, doorW, 128.0f } }
    };

    Room* currentRoom = &startRoom;
    std::vector<Room*> worldRooms = { &corridorRoom, &startRoom };

    constexpr float necklacePickupRange = 144.0f;

    bool debugMode = false;
    bool orcKilledEventSent = false;
    bool demoComplete = false;
    bool shouldQuit = false;
    std::vector<Character*> enemies = { &corridorOrc };
    std::vector<WorldDrop*> worldDrops;

    while (!WindowShouldClose() && !shouldQuit) {
        float dt = GetFrameTime();
        if (!demoComplete && IsKeyPressed(KEY_F1)) debugMode = !debugMode;

        if (!demoComplete && !dialogueManager.IsActive() && !player.IsDead() &&
            (IsKeyPressed(KEY_I) || IsKeyPressed(KEY_TAB))) {
            inventoryUI.Toggle();
        }
        inventoryUI.Update(player);

        if (!demoComplete) {
            for (Room* room : worldRooms) {
                room->Update(dt);
            }
        }

        std::vector<Rectangle> allColliders;
        for (const Room* room : worldRooms) {
            auto roomCols = room->GetColliders();
            allColliders.insert(allColliders.end(), roomCols.begin(), roomCols.end());
        }

        Vector2 mouseWorldPos = GetScreenToWorld2D(GetMousePosition(), camera);

        // Ruch, atak w strone kursora i AI wroga dzialaja tylko poza dialogiem i ekwipunkiem
        if (!demoComplete && !dialogueManager.IsActive() && !inventoryUI.IsOpen()) {
            player.Update(dt, allColliders, enemies, mouseWorldPos);
            corridorOrc.UpdateAI(dt, player, allColliders);
        }

        // Po zabiciu orka zaliczamy etap questa i upuszczamy klucz + zloto
        if (!demoComplete && corridorOrc.IsDead() && !orcKilledEventSent) {
            orcKilledEventSent = true;
            questManager.TriggerEvent("kill_orc", player);

            Item corridorKey;
            corridorKey.id = "corridor_key";
            corridorKey.name = "Zardzewialy Klucz";
            corridorKey.type = ItemType::Quest;
            corridorKey.isStackable = false;
            corridorKey.iconPath = "assets/key.png";

            Rectangle orcCol = corridorOrc.GetCollider();
            WorldDrop* keyDrop = new WorldDrop(
                { orcCol.x, orcCol.y - 12.0f },
                corridorKey,
                15,
                "assets/key.png"
            );
            worldDrops.push_back(keyDrop);
            corridorRoom.objects.push_back(keyDrop);
        }

        questManager.Update(dt);
        dialogueManager.Update(dt, player, questManager);
        UpdateMusicStream(backgroundMusic);

        Rectangle playerCollider = player.GetCollider();

        // Otwieranie drzwi (z uwzglednieniem klucza)
        const Door* nearbyDoor = nullptr;
        const Room* nearbyDoorRoom = nullptr;

        if (!demoComplete && !dialogueManager.IsActive() && !inventoryUI.IsOpen() && !player.IsDead()) {
            for (Room* room : worldRooms) {
                for (Door& door : room->doors) {
                    Rectangle worldTrigger = {
                        room->worldOrigin.x + door.trigger.x,
                        room->worldOrigin.y + door.trigger.y,
                        door.trigger.width,
                        door.trigger.height
                    };

                    if (door.state == DoorState::Closed &&
                        CheckCollisionRecs(playerCollider, worldTrigger)) {
                        nearbyDoor = &door;
                        nearbyDoorRoom = room;

                        if (IsKeyPressed(KEY_E) && (!door.requireKey || player.inventory.HasItem("corridor_key"))) {
                            door.state = DoorState::Open;
                            nearbyDoor = nullptr;
                        }
                    }
                }
            }
        }

        // Podnoszenie dropow z ziemi
        WorldDrop* nearbyDrop = nullptr;
        for (WorldDrop* drop : worldDrops) {
            if (drop->active && CheckCollisionRecs(playerCollider, drop->GetPickupZone())) {
                nearbyDrop = drop;
                break;
            }
        }

        if (!demoComplete && !dialogueManager.IsActive() && !inventoryUI.IsOpen() && !player.IsDead() && nearbyDrop && IsKeyPressed(KEY_E)) {
            nearbyDrop->active = false;
            player.inventory.AddItem(nearbyDrop->item);
            player.coinCount += nearbyDrop->goldAmount;
        }

        Vector2 pCenter = { playerCollider.x + playerCollider.width * 0.5f, playerCollider.y + playerCollider.height * 0.5f };
        for (Room* room : worldRooms) {
            Rectangle roomBounds = { room->worldOrigin.x, room->worldOrigin.y, room->GetWidth(TILE_SIZE), room->GetHeight(TILE_SIZE) };
            if (CheckCollisionPointRec(pCenter, roomBounds)) {
                currentRoom = room;
                break;
            }
        }

        const Door& demoExitDoor = corridorRoom.doors.front();
        const float demoExitMinX = corridorRoom.worldOrigin.x + demoExitDoor.opening.x;
        const float demoExitMaxX = demoExitMinX + demoExitDoor.opening.width;
        if (!demoComplete && demoExitDoor.state == DoorState::Open &&
            pCenter.y < corridorRoom.worldOrigin.y &&
            pCenter.x >= demoExitMinX && pCenter.x <= demoExitMaxX) {
            demoComplete = true;
        }

        // Kinowa kamera (zblizenie podczas rozmowy, powrot do gracza po zakonczeniu)
        Vector2 defaultCamTarget = { roundf(player.position.x + 20.0f), roundf(player.position.y + 20.0f) };
        dialogueManager.ApplyCamera(camera, defaultCamTarget, dt);

        // Podnoszenie amuletu ze stolu
        const Rectangle necklaceBounds = {
            necklace.position.x,
            necklace.position.y,
            static_cast<float>(necklace.width),
            static_cast<float>(necklace.height)
        };
        const float playerCenterX = playerCollider.x + playerCollider.width * 0.5f;
        const float playerCenterY = playerCollider.y + playerCollider.height * 0.5f;
        const float closestNecklaceX = std::clamp(playerCenterX, necklaceBounds.x, necklaceBounds.x + necklaceBounds.width);
        const float closestNecklaceY = std::clamp(playerCenterY, necklaceBounds.y, necklaceBounds.y + necklaceBounds.height);
        const float distanceX = playerCenterX - closestNecklaceX;
        const float distanceY = playerCenterY - closestNecklaceY;
        const bool inNecklacePickupRange = distanceX * distanceX + distanceY * distanceY <= necklacePickupRange * necklacePickupRange;

        bool canInteract = !demoComplete &&
            !dialogueManager.IsActive() &&
            !inventoryUI.IsOpen() &&
            !player.IsDead() &&
            (currentRoom == &startRoom) &&
            necklace.active &&
            inNecklacePickupRange;

        if (canInteract && IsKeyPressed(KEY_E)) {
            necklace.active = false;

            Item amulet;
            amulet.id = "necklace";
            amulet.name = "Amulet";
            amulet.type = ItemType::Quest;
            amulet.isStackable = false;
            amulet.iconPath = "assets/necklace.png";
            player.inventory.AddItem(amulet);

            questManager.TriggerEvent("pickup_necklace", player);
        }

        // Interakcja z mieszkancem
        Rectangle villagerTalkZone = villager.GetCollider();
        villagerTalkZone.x -= 24.0f;
        villagerTalkZone.y -= 24.0f;
        villagerTalkZone.width += 48.0f;
        villagerTalkZone.height += 48.0f;

        const bool canTalkToVillager = !demoComplete &&
            !dialogueManager.IsActive() &&
            !inventoryUI.IsOpen() &&
            !player.IsDead() &&
            (currentRoom == &startRoom) &&
            CheckCollisionRecs(player.GetCollider(), villagerTalkZone);

        if (canTalkToVillager && IsKeyPressed(KEY_E)) {
            dialogueManager.StartDialogue(1, player.position, villager.position, player, questManager);
        }

        std::vector<Entity*> renderList;
        if (player.active) renderList.push_back(&player);
        for (const Room* room : worldRooms) {
            room->CollectEntities(renderList);
        }

        std::sort(renderList.begin(), renderList.end(), [](const Entity* a, const Entity* b) {
            return a->GetSortY() < b->GetSortY();
            });

        BeginDrawing();
        ClearBackground(BLACK);
        BeginMode2D(camera);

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

        // 2. Tylne sciany, drzwi i gorne mury
        for (const Room* room : worldRooms) {
            const float drawRoomW = room->GetWidth(TILE_SIZE);
            const float originX = room->worldOrigin.x;
            const float wallY = room->worldOrigin.y + room->backWallY;
            const float backH = room->backWall.height * scale;

            const Door* northPassage = nullptr;
            for (const Door& door : room->doors) {
                if (door.side == DoorSide::North && door.opening.width > 0.0f && door.opening.height > 0.0f) {
                    northPassage = &door;
                    break;
                }
            }

            if (room->backWall.id > 0) {
                if (northPassage) {
                    const float leftW = northPassage->opening.x;
                    const float rightX = northPassage->opening.x + northPassage->opening.width;
                    const float rightW = drawRoomW - rightX;

                    if (leftW > 0.0f) {
                        DrawTexturePro(room->backWall, { 0.0f, 0.0f, leftW / scale, (float)room->backWall.height },
                            { originX, wallY, leftW, backH }, { 0.0f, 0.0f }, 0.0f, WHITE);
                    }
                    if (rightW > 0.0f) {
                        DrawTexturePro(room->backWall, { rightX / scale, 0.0f, rightW / scale, (float)room->backWall.height },
                            { originX + rightX, wallY, rightW, backH }, { 0.0f, 0.0f }, 0.0f, WHITE);
                    }

                    const float doorTopY = northPassage->trigger.y - doorH;
                    const float headerH = doorTopY - northPassage->opening.y;
                    if (headerH > 0.0f) {
                        DrawTexturePro(
                            room->backWall,
                            { northPassage->opening.x / scale, 0.0f,
                              northPassage->opening.width / scale, headerH / scale },
                            { originX + northPassage->opening.x,
                              wallY + northPassage->opening.y,
                              northPassage->opening.width, headerH },
                            { 0.0f, 0.0f }, 0.0f, WHITE
                        );
                    }
                }
                else {
                    DrawTexturePro(room->backWall, { 0.0f, 0.0f, drawRoomW / scale, (float)room->backWall.height },
                        { originX, wallY, drawRoomW, backH }, { 0.0f, 0.0f }, 0.0f, WHITE);
                }
            }

            for (const Door& door : room->doors) {
                if (door.side != DoorSide::North || doorTex.id <= 0 || door.state == DoorState::Open) continue;

                Rectangle srcDoor = { 0.0f, 0.0f, (float)doorTex.width, (float)doorTex.height };
                Rectangle dstDoor = {
                    originX + door.trigger.x,
                    room->worldOrigin.y + door.trigger.y - doorH,
                    door.trigger.width,
                    doorH
                };
                DrawTexturePro(doorTex, srcDoor, dstDoor, { 0.0f, 0.0f }, 0.0f, WHITE);
            }

            if (topWall.id > 0) {
                if (northPassage) {
                    const float leftW = northPassage->opening.x - sideWallW;
                    const float rightX = northPassage->opening.x + northPassage->opening.width;
                    const float rightW = (drawRoomW - sideWallW) - rightX;

                    if (leftW > 0.0f) {
                        DrawTexturePro(topWall, { 0.0f, 0.0f, leftW / scale, (float)topWall.height },
                            { originX + sideWallW, room->worldOrigin.y - topWallH, leftW, topWallH }, { 0.0f, 0.0f }, 0.0f, WHITE);
                    }
                    if (rightW > 0.0f) {
                        DrawTexturePro(topWall, { 0.0f, 0.0f, rightW / scale, (float)topWall.height },
                            { originX + rightX, room->worldOrigin.y - topWallH, rightW, topWallH }, { 0.0f, 0.0f }, 0.0f, WHITE);
                    }
                }
                else {
                    const float innerRoomW = drawRoomW - 2.0f * sideWallW;
                    DrawTexturePro(topWall, { 0.0f, 0.0f, innerRoomW / scale, (float)topWall.height },
                        { originX + sideWallW, room->worldOrigin.y - topWallH, innerRoomW, topWallH }, { 0.0f, 0.0f }, 0.0f, WHITE);
                }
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

        // 3. Postac, NPC, przeciwnicy, dropy i meble (Y-Sort + nakladka sciany startRoom)
        auto drawStartRoomWallOverlay = [&]() {
            const float startW = startRoom.GetWidth(TILE_SIZE);
            const float backH = startRoom.backWall.height * scale;
            const float headerH = backH - doorH;

            if (startRoom.backWall.id > 0 && headerH > 0.0f) {
                DrawTexturePro(
                    startRoom.backWall,
                    { startDoorX / scale, 0.0f, doorW / scale, headerH / scale },
                    { startDoorX, 0.0f, doorW, headerH },
                    { 0.0f, 0.0f }, 0.0f, WHITE
                );
            }

            const float partX = startDoorX + doorW;
            const float partW = startW - partX;
            if (startRoom.backWall.id > 0 && partW > 0.0f) {
                DrawTexturePro(
                    startRoom.backWall,
                    { partX / scale, 0.0f, partW / scale, (float)startRoom.backWall.height },
                    { partX, 0.0f, partW, backH },
                    { 0.0f, 0.0f }, 0.0f, WHITE
                );
            }

            if (topWall.id > 0) {
                const float topSpanW = (startW - sideWallW) - startDoorX;
                if (topSpanW > 0.0f) {
                    DrawTexturePro(
                        topWall,
                        { 0.0f, 0.0f, topSpanW / scale, (float)topWall.height },
                        { startDoorX, -topWallH, topSpanW, topWallH },
                        { 0.0f, 0.0f }, 0.0f, WHITE
                    );
                }
            }
            };

        bool wallOverlayDrawn = false;
        const float wallSortY = 128.0f;

        for (const Entity* e : renderList) {
            if (!wallOverlayDrawn && e->GetSortY() >= wallSortY) {
                drawStartRoomWallOverlay();
                wallOverlayDrawn = true;
            }
            if (e == &cat) {
                DrawEllipse((int)(catX + catW * 0.5f), (int)(catY + catH - 4.0f), 14, 5, Fade(BLACK, 0.35f));
            }
            e->Draw();
        }
        if (!wallOverlayDrawn) {
            drawStartRoomWallOverlay();
        }

        // 4. Boczne i dolne sciany dla wszystkich pokoi
        for (const Room* room : worldRooms) {
            float rW = room->GetWidth(TILE_SIZE);
            float rH = room->GetHeight(TILE_SIZE);
            float rInnerW = rW - 2.0f * sideWallW;
            float totalFrameH = rH + topWallH + bottomWallH;
            float ox = room->worldOrigin.x;
            float oy = room->worldOrigin.y;

            if (sideWall.id > 0) {
                float leftWallH = (room == &corridorRoom) ? (-oy + topWallH) : totalFrameH;
                Rectangle srcLeft = { 0.0f, 0.0f, (float)sideWall.width, (float)sideWall.height };
                Rectangle dstLeft = { ox, oy - topWallH, (float)sideWallW, leftWallH };
                DrawTexturePro(sideWall, srcLeft, dstLeft, { 0.0f, 0.0f }, 0.0f, WHITE);

                Rectangle srcRight = { 0.0f, 0.0f, -(float)sideWall.width, (float)sideWall.height };
                Rectangle dstRight = { ox + rW - sideWallW, oy - topWallH, (float)sideWallW, totalFrameH };
                DrawTexturePro(sideWall, srcRight, dstRight, { 0.0f, 0.0f }, 0.0f, WHITE);
            }

            if (topWall.id > 0) {
                if (room == &corridorRoom) {
                    float rightStart = startRoom.GetWidth(TILE_SIZE) - ox;
                    float rightW = (rW - sideWallW) - rightStart;

                    if (rightW > 0.0f) {
                        DrawTexturePro(topWall, { 0.0f, 0.0f, rightW / scale, -(float)topWall.height },
                            { ox + rightStart, oy + rH, rightW, (float)bottomWallH }, { 0.0f, 0.0f }, 0.0f, WHITE);
                    }
                }
                else {
                    Rectangle srcBot = { 0.0f, 0.0f, rInnerW / scale, -(float)topWall.height };
                    Rectangle dstBot = { ox + sideWallW, oy + rH, rInnerW, (float)bottomWallH };
                    DrawTexturePro(topWall, srcBot, dstBot, { 0.0f, 0.0f }, 0.0f, WHITE);
                    DrawRectangle((int)(ox + sideWallW), (int)(oy + rH), (int)rInnerW, 4, Color{ 120, 118, 113, 255 });
                }
            }
        }

        // 5. Podglad debugowania pod F1
        if (debugMode) {
            for (const Room* room : worldRooms) {
                for (const Rectangle& wallCol : room->wallColliders) {
                    DrawRectangleLinesEx({ room->worldOrigin.x + wallCol.x, room->worldOrigin.y + wallCol.y, wallCol.width, wallCol.height }, 2.0f, BLUE);
                }
                for (const Door& door : room->doors) {
                    DrawRectangleLinesEx({ room->worldOrigin.x + door.trigger.x, room->worldOrigin.y + door.trigger.y, door.trigger.width, door.trigger.height }, 2.0f, GREEN);
                }
            }
            for (const Entity* e : renderList) {
                if (e->hasCollision) DrawRectangleLinesEx(e->GetCollider(), 2.0f, RED);
            }
            if (player.IsAttackHitboxActive()) {
                DrawRectangleLinesEx(player.GetAttackHitbox(), 2.0f, SKYBLUE);
            }
            if (!corridorOrc.IsDead()) {
                Rectangle oc = corridorOrc.GetCollider();
                DrawCircleLines((int)(oc.x + oc.width * 0.5f), (int)(oc.y + oc.height * 0.5f), corridorOrc.GetAggroRange(), YELLOW);
                if (corridorOrc.IsAttackHitboxActive()) {
                    DrawRectangleLinesEx(corridorOrc.GetAttackHitbox(), 2.0f, ORANGE);
                }
            }
        }

        EndMode2D();

        // 6. UI (prompty interakcji, pasek HP, HUD zadan, dialogi, ekwipunek i ekran porazki)
        if (!demoComplete && canTalkToVillager) {
            Vector2 promptPosition = GetWorldToScreen2D(
                { villager.position.x + 48.0f, villager.position.y },
                camera
            );
            dialogueManager.DrawPrompt(
                "Porozmawiaj z mieszkancem",
                promptPosition,
                DialogueIcon::Talk,
                dialogueManager.HasNewDialogue(1, player, questManager)
            );
        }
        else if (!demoComplete && canInteract) {
            Vector2 promptPosition = GetWorldToScreen2D(
                { necklace.position.x + necklace.width * 0.5f, necklace.position.y },
                camera
            );
            dialogueManager.DrawPrompt("Podnies amulet", promptPosition, DialogueIcon::Quest);
        }
        else if (!demoComplete && nearbyDrop) {
            Vector2 promptPosition = GetWorldToScreen2D(
                { nearbyDrop->position.x + nearbyDrop->size * 0.5f, nearbyDrop->position.y },
                camera
            );
            dialogueManager.DrawPrompt(
                TextFormat("Podnies (%s + %d zlota)", nearbyDrop->item.name.c_str(), nearbyDrop->goldAmount),
                promptPosition,
                DialogueIcon::Quest
            );
        }
        else if (!demoComplete && nearbyDoor && nearbyDoorRoom) {
            Vector2 promptPosition = GetWorldToScreen2D(
                {
                    nearbyDoorRoom->worldOrigin.x + nearbyDoor->trigger.x + nearbyDoor->trigger.width * 0.5f,
                    nearbyDoorRoom->worldOrigin.y + nearbyDoor->trigger.y - doorH
                },
                camera
            );

            bool canOpenDoor = !nearbyDoor->requireKey || player.inventory.HasItem("corridor_key");
            if (canOpenDoor) {
                dialogueManager.DrawPrompt("Otworz drzwi", promptPosition, doorIconTex, true);
            }
            else {
                dialogueManager.DrawPrompt("Wymagany klucz", promptPosition, doorIconTex, false);
            }
        }

        if (!demoComplete && !dialogueManager.IsActive()) {
            questManager.drawHUD();

            // Pasek HP gracza w lewym gornym rogu
            int barX = 24, barY = 24, barW = 240, barH = 22;
            float hpRatio = (float)player.GetHp() / (float)player.GetMaxHp();

            DrawRectangle(barX - 4, barY - 4, barW + 8, barH + 8, Color{ 16, 18, 24, 210 });
            DrawRectangleLinesEx({ (float)(barX - 4), (float)(barY - 4), (float)(barW + 8), (float)(barH + 8) }, 2.0f, Color{ 217, 155, 38, 220 });
            DrawRectangle(barX, barY, (int)(barW * hpRatio), barH, Color{ 184, 50, 50, 255 });
            DrawText(TextFormat("HP: %d / %d", player.GetHp(), player.GetMaxHp()), barX + 10, barY + 3, 16, Color{ 232, 226, 213, 255 });
            DrawText("[I] Ekwipunek", barX, barY + barH + 10, 16, Color{ 205, 200, 190, 220 });
        }

        dialogueManager.Draw();
        inventoryUI.Draw(player);

        if (player.IsDead()) {
            DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.72f));
            const char* deadText = "POLEGLES W WALCE";
            DrawText(deadText, (GetScreenWidth() - MeasureText(deadText, 44)) / 2, GetScreenHeight() / 2 - 22, 44, Color{ 184, 50, 50, 255 });
        }

        if (demoComplete) {
            DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.88f));
            const char* completeText = "DEMO UKONCZONE";
            DrawText(completeText, (GetScreenWidth() - MeasureText(completeText, 44)) / 2,
                GetScreenHeight() / 2 - 22, 44, Color{ 217, 155, 38, 255 });
        }

        // Przycisk zamkniecia gry [X] w prawym gornym rogu ekranu
        const float exitScale = 3.0f;
        const float exitIconSize = 11.0f * exitScale;
        const Rectangle exitBtnRect = {
            (float)GetScreenWidth() - exitIconSize - 20.0f,
            16.0f,
            exitIconSize,
            exitIconSize
        };
        const Rectangle exitHitRect = {
            exitBtnRect.x - 5.0f,
            exitBtnRect.y - 5.0f,
            exitBtnRect.width + 10.0f,
            exitBtnRect.height + 10.0f
        };
        const bool exitHovered = CheckCollisionPointRec(GetMousePosition(), exitHitRect);
        DrawRectangleRec(exitHitRect, exitHovered ? Color{ 43, 46, 53, 235 } : Color{ 16, 18, 24, 200 });
        DrawRectangleLinesEx(exitHitRect, 1.5f, exitHovered ? Color{ 217, 155, 38, 220 } : Color{ 95, 98, 105, 160 });
        dialogueManager.DrawIcon(DialogueIcon::Exit, exitBtnRect.x, exitBtnRect.y, exitScale, exitHovered ? WHITE : Color{ 225, 225, 225, 235 });

        if (exitHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            shouldQuit = true;
        }

        EndDrawing();
    }

    StopMusicStream(backgroundMusic);
    UnloadMusicStream(backgroundMusic);
    CloseAudioDevice();

    inventoryUI.Unload();
    dialogueManager.Unload();
    player.Unload();
    startRoom.Unload();
    corridorRoom.Unload();
    for (WorldDrop* drop : worldDrops) {
        delete drop;
    }
    UnloadTexture(woodTile);
    UnloadTexture(stoneTile);
    UnloadTexture(sideWall);
    UnloadTexture(topWall);
    UnloadTexture(doorTex);
    UnloadTexture(doorIconTex);
    CloseWindow();
    return 0;
}