#ifndef GAME_INVENTORY_H_
#define GAME_INVENTORY_H_

#include <memory>
#include <vector>

#include "item.h"

class Robot;

class Inventory {
public:
	void Add(std::shared_ptr<const Item> item);

	int count() const;
	const Item& item_at(int index) const;

	// Использует предмет и убирает его из инвентаря.
	bool UseItem(int index, Robot& user);

private:
	std::vector<std::shared_ptr<const Item>> items_;
};

#endif