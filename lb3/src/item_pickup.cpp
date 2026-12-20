#include "item_pickup.h"
#include "robot.h"

#include <utility>

ItemPickup::ItemPickup(std::shared_ptr<const Item> item) : item_(std::move(item)) {}

StatusId ItemPickup::Id() const {
	return StatusId::kItemPickup;
}

std::string ItemPickup::Name() const {
	return "Предмет";
}

void ItemPickup::OnApply(Robot& owner) {
	Inventory* inventory = owner.inventory();
	if (inventory != nullptr) {
		inventory->Add(item_);
	}
}

//мгновенный статус
bool ItemPickup::IsExpired() const {
	return true ;
}

const Item& ItemPickup::item() const {
	return *item_;
}


void ItemPickup::Combine(const Status&) {}

std::unique_ptr<Status> ItemPickup::Clone() const {
	return std::make_unique<ItemPickup>(item_);
}