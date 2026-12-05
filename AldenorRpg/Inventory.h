#pragma once
#include <string>
#include <unordered_map>

enum class ItemType {
	Quest,
	Weapon,
	Consumables,
	Alchemy,
	Crafts,
	Special
};

struct Item {
	std::string id;
	std::string name;
	ItemType type;
	bool isStackable = false;
	bool isEquipped = false;
	int count = 1;
	std::string iconPath = "";
};

struct Inventory {

	//map that holds all the items in an inventory
	std::unordered_map<int, Item> items;
	int nextInstanceId = 1;

	//all the methods of Inventory
	void AddItem(const Item& newItem);
	bool RemoveItem(int instanceId, int amount = 1);
	bool HasItem(const std::string& itemId, int minAmount = 1) const;

};