#include "Inventory.h"

void Inventory::AddItem(const Item& newItem) {

	//If it's stackable and there is an existing item that has the same id and is stackable then we just change the count of that item

	if (newItem.isStackable) {
		for (auto& [uid, existingItem] : items) {
			if (existingItem.id == newItem.id) {
				existingItem.count += newItem.count;
				return;
			}
		}
	}

	//if its not stackable or its stackable but its the first item of that id
	Item itemToAdd = newItem;

	//If its not stackable
	if (!itemToAdd.isStackable) {
		itemToAdd.count = 1;
	}

	//Giving the next free id
	items[nextInstanceId++] = itemToAdd;
}
bool Inventory::RemoveItem(int instanceId,int amount){
	auto it = items.find(instanceId);

	//Safequard not to delete an item if his count is less than the amount we try to remove, or if the player doesnt have an item we are trying to remove
	if (it == items.end() || it->second.count < amount) {
		return false;
	}

	//if nothin goes wrong we subtract
	it->second.count -= amount;

	//If there is no items of this type left we just erase it from the inventory
	if (it->second.count <= 0) {
		items.erase(it);
	}
	return true;
}

//Func used for example for checking if player has a quest item thats needed to progress the quest

bool Inventory::HasItem(const std::string& ItemId,int minAmount ) const{

	//total amount of items we have
	int total = 0;

	//we check the items map for itemId that matches the Id we are looking for
	for (const auto& [uid, item] : items) {

		if (item.id == ItemId) {

			//if we get something we add it to the total
			total += item.count;

			//if we have enough items of that type it returns true
			if (total >= minAmount)return true;
		}
	}

	//If we dont have enough of that item the func returns false
	return false;

}