#pragma once
#include "raylib.h"
#include "Player.h"
#include <string>
#include <unordered_map>
#include <vector>

class InventoryUI {
public:
    void LoadAssets(
        const char* bgPath = "assets/inv-bg.png",
        const char* slotPath = "assets/inv-slot.png",
        const char* selectedSlotPath = "assets/select-slot.png",
        const char* coinPath = "assets/coin.png"
    );
    void LoadIcon(const std::string& itemId, const char* texturePath);
    void Unload();

    void Toggle();
    void Close();
    bool IsOpen() const { return isOpen; }

    void Update(const Player& player);
    void Draw(const Player& player) const;

private:
    static constexpr int UI_SCALE = 4;
    static constexpr int BG_PX_W = 114;
    static constexpr int BG_PX_H = 114;

    static constexpr int COLS = 5;
    static constexpr int ROWS = 4;
    static constexpr int TOTAL_SLOTS = COLS * ROWS;
    static constexpr int SLOT_SIZE = 18 * UI_SCALE; // 72 px
    static constexpr int SLOT_GAP = 2 * UI_SCALE;   // 8 px

    bool isOpen = false;
    int selectedSlot = 0;

    Texture2D bgTexture = { 0 };
    Texture2D slotTexture = { 0 };
    Texture2D selectedSlotTexture = { 0 };
    Texture2D coinTexture = { 0 };

    std::unordered_map<std::string, Texture2D> itemIcons;
    mutable std::unordered_map<std::string, Texture2D> pathIconCache;

    Texture2D GetItemTexture(const Item& item) const;
    std::vector<int> GetSortedInstanceIds(const Inventory& inventory) const;
    const char* GetItemTypeLabel(ItemType type) const;
    Color GetItemTypeColor(ItemType type) const;
};