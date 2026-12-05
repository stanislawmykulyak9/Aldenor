#include "InventoryUI.h"
#include <algorithm>

namespace {
    Texture2D LoadCrispTexture(const char* path) {
        if (!path || path[0] == '\0' || !FileExists(path)) return { 0 };
        Texture2D tex = LoadTexture(path);
        SetTextureFilter(tex, TEXTURE_FILTER_POINT);
        return tex;
    }
}

void InventoryUI::LoadAssets(
    const char* bgPath,
    const char* slotPath,
    const char* selectedSlotPath,
    const char* coinPath
) {
    bgTexture = LoadCrispTexture(bgPath);
    slotTexture = LoadCrispTexture(slotPath);
    selectedSlotTexture = LoadCrispTexture(selectedSlotPath);
    coinTexture = LoadCrispTexture(coinPath);
}

void InventoryUI::LoadIcon(const std::string& itemId, const char* texturePath) {
    Texture2D tex = LoadCrispTexture(texturePath);
    if (tex.id <= 0) return;

    auto it = itemIcons.find(itemId);
    if (it != itemIcons.end() && it->second.id > 0) {
        UnloadTexture(it->second);
    }
    itemIcons[itemId] = tex;
}

void InventoryUI::Unload() {
    if (bgTexture.id > 0) { UnloadTexture(bgTexture); bgTexture = { 0 }; }
    if (slotTexture.id > 0) { UnloadTexture(slotTexture); slotTexture = { 0 }; }
    if (selectedSlotTexture.id > 0) { UnloadTexture(selectedSlotTexture); selectedSlotTexture = { 0 }; }
    if (coinTexture.id > 0) { UnloadTexture(coinTexture); coinTexture = { 0 }; }

    for (auto& [id, tex] : itemIcons) {
        if (tex.id > 0) UnloadTexture(tex);
    }
    itemIcons.clear();

    for (auto& [path, tex] : pathIconCache) {
        if (tex.id > 0) UnloadTexture(tex);
    }
    pathIconCache.clear();
}

Texture2D InventoryUI::GetItemTexture(const Item& item) const {
    auto byId = itemIcons.find(item.id);
    if (byId != itemIcons.end() && byId->second.id > 0) {
        return byId->second;
    }

    if (!item.iconPath.empty()) {
        auto byPath = pathIconCache.find(item.iconPath);
        if (byPath != pathIconCache.end()) {
            return byPath->second;
        }
        Texture2D loaded = LoadCrispTexture(item.iconPath.c_str());
        pathIconCache[item.iconPath] = loaded;
        return loaded;
    }

    return { 0 };
}

void InventoryUI::Toggle() {
    isOpen = !isOpen;
    if (isOpen) {
        selectedSlot = 0;
    }
}

void InventoryUI::Close() {
    isOpen = false;
}

std::vector<int> InventoryUI::GetSortedInstanceIds(const Inventory& inventory) const {
    std::vector<int> ids;
    ids.reserve(inventory.items.size());
    for (const auto& [uid, item] : inventory.items) {
        ids.push_back(uid);
    }
    std::sort(ids.begin(), ids.end());
    return ids;
}

void InventoryUI::Update(const Player& player) {
    if (!isOpen) return;

    if (IsKeyPressed(KEY_ESCAPE)) {
        Close();
        return;
    }

    if (IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT)) {
        selectedSlot = (selectedSlot + 1) % TOTAL_SLOTS;
    }
    if (IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT)) {
        selectedSlot = (selectedSlot - 1 + TOTAL_SLOTS) % TOTAL_SLOTS;
    }
    if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) {
        selectedSlot = (selectedSlot + COLS) % TOTAL_SLOTS;
    }
    if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) {
        selectedSlot = (selectedSlot - COLS + TOTAL_SLOTS) % TOTAL_SLOTS;
    }

    const int panelW = BG_PX_W * UI_SCALE;
    const int panelH = BG_PX_H * UI_SCALE;
    const int panelX = (GetScreenWidth() - panelW) / 2;
    const int panelY = (GetScreenHeight() - panelH) / 2;

    const int gridStartX = panelX + 8 * UI_SCALE;
    const int gridStartY = panelY + 20 * UI_SCALE;

    Vector2 mouse = GetMousePosition();
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        for (int i = 0; i < TOTAL_SLOTS; ++i) {
            int col = i % COLS;
            int row = i / COLS;
            Rectangle slotRect = {
                (float)(gridStartX + col * (SLOT_SIZE + SLOT_GAP)),
                (float)(gridStartY + row * (SLOT_SIZE + SLOT_GAP)),
                (float)SLOT_SIZE,
                (float)SLOT_SIZE
            };

            if (CheckCollisionPointRec(mouse, slotRect)) {
                selectedSlot = i;
                break;
            }
        }
    }
}

void InventoryUI::Draw(const Player& player) const {
    if (!isOpen) return;

    const int screenW = GetScreenWidth();
    const int screenH = GetScreenHeight();
    DrawRectangle(0, 0, screenW, screenH, Fade(BLACK, 0.55f));

    const int panelW = BG_PX_W * UI_SCALE;
    const int panelH = BG_PX_H * UI_SCALE;
    const int panelX = (screenW - panelW) / 2;
    const int panelY = (screenH - panelH) / 2;

    // 1. Tlo okna (Twoj asset inv_bg.png lub ramka zastepcza)
    if (bgTexture.id > 0) {
        DrawTexturePro(
            bgTexture,
            { 0.0f, 0.0f, (float)bgTexture.width, (float)bgTexture.height },
            { (float)panelX, (float)panelY, (float)panelW, (float)panelH },
            { 0.0f, 0.0f }, 0.0f, WHITE
        );
    }
    else {
        DrawRectangle(panelX, panelY, panelW, panelH, Color{ 14, 16, 22, 242 });
        DrawRectangleLinesEx({ (float)panelX, (float)panelY, (float)panelW, (float)panelH }, 2.0f, Color{ 217, 155, 38, 220 });
        DrawRectangle(panelX + 32, panelY + 58, panelW - 64, 1, Color{ 217, 155, 38, 110 });
    }

    // 2. Naglowek + licznik zlota z ikonka monety
    DrawText("EKWIPUNEK", panelX + 32, panelY + 22, 24, Color{ 245, 201, 76, 255 });

    if (coinTexture.id > 0) {
        const char* goldText = TextFormat("%d", player.coinCount);
        int goldW = MeasureText(goldText, 20);
        int textX = panelX + panelW - goldW - 32;
        float iconSize = 24.0f;
        float iconX = (float)textX - iconSize - 8.0f;
        float iconY = (float)(panelY + 22);

        DrawTexturePro(
            coinTexture,
            { 0.0f, 0.0f, (float)coinTexture.width, (float)coinTexture.height },
            { iconX, iconY, iconSize, iconSize },
            { 0.0f, 0.0f }, 0.0f, WHITE
        );
        DrawText(goldText, textX, panelY + 25, 20, Color{ 232, 226, 213, 255 });
    }
    else {
        const char* goldText = TextFormat("Zloto: %d", player.coinCount);
        int goldW = MeasureText(goldText, 20);
        DrawText(goldText, panelX + panelW - goldW - 32, panelY + 25, 20, Color{ 232, 226, 213, 255 });
    }

    const int gridStartX = panelX + 8 * UI_SCALE;
    const int gridStartY = panelY + 20 * UI_SCALE;
    std::vector<int> ids = GetSortedInstanceIds(player.inventory);

    // 3. Siatka slotow (Twoje inv_slot.png + inv_slot_selected.png)
    for (int i = 0; i < TOTAL_SLOTS; ++i) {
        int col = i % COLS;
        int row = i / COLS;
        int sx = gridStartX + col * (SLOT_SIZE + SLOT_GAP);
        int sy = gridStartY + row * (SLOT_SIZE + SLOT_GAP);
        bool isSelected = (i == selectedSlot);

        if (slotTexture.id > 0) {
            DrawTexturePro(
                slotTexture,
                { 0.0f, 0.0f, (float)slotTexture.width, (float)slotTexture.height },
                { (float)sx, (float)sy, (float)SLOT_SIZE, (float)SLOT_SIZE },
                { 0.0f, 0.0f }, 0.0f, WHITE
            );
        }
        else {
            DrawRectangle(sx, sy, SLOT_SIZE, SLOT_SIZE, Color{ 24, 27, 36, 255 });
            DrawRectangleLinesEx({ (float)sx, (float)sy, (float)SLOT_SIZE, (float)SLOT_SIZE }, 1.0f, Color{ 75, 80, 92, 200 });
        }

        if (i < (int)ids.size()) {
            const Item& item = player.inventory.items.at(ids[i]);
            Texture2D tex = GetItemTexture(item);

            if (tex.id > 0) {
                float maxIconSize = (float)(SLOT_SIZE - 16);
                float scale = std::min(maxIconSize / (float)tex.width, maxIconSize / (float)tex.height);
                float dstW = tex.width * scale;
                float dstH = tex.height * scale;
                float dstX = sx + (SLOT_SIZE - dstW) * 0.5f;
                float dstY = sy + (SLOT_SIZE - dstH) * 0.5f;

                DrawTexturePro(
                    tex,
                    { 0.0f, 0.0f, (float)tex.width, (float)tex.height },
                    { dstX, dstY, dstW, dstH },
                    { 0.0f, 0.0f }, 0.0f, WHITE
                );
            }
            else {
                Color badgeColor = GetItemTypeColor(item.type);
                DrawRectangle(sx + 16, sy + 16, SLOT_SIZE - 32, SLOT_SIZE - 32, Fade(badgeColor, 0.25f));
                DrawRectangleLinesEx({ (float)(sx + 16), (float)(sy + 16), (float)(SLOT_SIZE - 32), (float)(SLOT_SIZE - 32) }, 1.0f, badgeColor);
                std::string letter = item.name.empty() ? "?" : item.name.substr(0, 1);
                int lw = MeasureText(letter.c_str(), 22);
                DrawText(letter.c_str(), sx + (SLOT_SIZE - lw) / 2, sy + (SLOT_SIZE - 22) / 2, 22, badgeColor);
            }

            if (item.isStackable && item.count > 1) {
                const char* countText = TextFormat("x%d", item.count);
                int cw = MeasureText(countText, 14);
                DrawText(countText, sx + SLOT_SIZE - cw - 6, sy + SLOT_SIZE - 18, 14, Color{ 232, 226, 213, 255 });
            }
        }

        if (isSelected) {
            if (selectedSlotTexture.id > 0) {
                DrawTexturePro(
                    selectedSlotTexture,
                    { 0.0f, 0.0f, (float)selectedSlotTexture.width, (float)selectedSlotTexture.height },
                    { (float)sx, (float)sy, (float)SLOT_SIZE, (float)SLOT_SIZE },
                    { 0.0f, 0.0f }, 0.0f, WHITE
                );
            }
            else {
                DrawRectangleLinesEx({ (float)sx, (float)sy, (float)SLOT_SIZE, (float)SLOT_SIZE }, 2.0f, Color{ 245, 201, 76, 255 });
            }
        }
    }

    // 4. Dolny pasek: nazwa i typ wybranego przedmiotu (gdy slot nie jest pusty)
    if (selectedSlot < (int)ids.size()) {
        int footerY = panelY + panelH - 42;
        const Item& item = player.inventory.items.at(ids[selectedSlot]);
        DrawText(item.name.c_str(), panelX + 32, footerY, 18, Color{ 232, 226, 213, 255 });

        const char* typeLabel = GetItemTypeLabel(item.type);
        int typeW = MeasureText(typeLabel, 16);
        DrawText(typeLabel, panelX + panelW - typeW - 32, footerY + 2, 16, GetItemTypeColor(item.type));
    }
}

const char* InventoryUI::GetItemTypeLabel(ItemType type) const {
    switch (type) {
    case ItemType::Quest:       return "Przedmiot fabularny";
    case ItemType::Weapon:      return "Bron";
    case ItemType::Consumables: return "Przedmiot uzytkowy";
    case ItemType::Alchemy:     return "Alchemia";
    case ItemType::Crafts:      return "Rzemioslo";
    case ItemType::Special:     return "Specjalny";
    default:                    return "Przedmiot";
    }
}

Color InventoryUI::GetItemTypeColor(ItemType type) const {
    switch (type) {
    case ItemType::Quest:       return Color{ 245, 201, 76, 255 };
    case ItemType::Weapon:      return Color{ 130, 185, 245, 255 };
    case ItemType::Consumables: return Color{ 115, 215, 135, 255 };
    default:                    return Color{ 195, 195, 205, 255 };
    }
}