#include "inventory.h"

#include <utility>

void Inventory::Add(std::shared_ptr<const Item> item) {
	if (item) {
		items_.push_back(std::move(item));
	}
}

int Inventory::count() const {
	return static_cast<int>(items_.size());
}

const Item& Inventory::item_at(int index) const {
	return *items_[index];
}

bool Inventory::UseItem(int index, Robot& user) {
	if (index < 0 || index >= count()) {
		return false;
	}
	std::shared_ptr<const Item> item = items_[index];
	items_.erase(items_.begin() + index);
	item->Use(user);
	return true;
}
