#include "item_text.h"

#include "attack_potion.h"
#include "energy_potion.h"
#include "health_potion.h"

std::string ItemText::Write(const Item& item) const {
	const HealthPotion* health = dynamic_cast<const HealthPotion*>(&item);
	if (health != nullptr)
		return "health " + std::to_string(health->amount());
	const EnergyPotion* energy = dynamic_cast<const EnergyPotion*>(&item);
	if (energy != nullptr)	
		return "energy " + std::to_string(energy->amount());
	const AttackPotion* attack = dynamic_cast<const AttackPotion*>(&item);
	if (attack != nullptr)
		return "attack " + std::to_string(attack->bonus()) + " " + std::to_string(attack->turns());
	return "";
}

std::shared_ptr<const Item> ItemText::Read(std::istringstream& values) const {
	std::string kind;
	values >> kind;
	int first = 0, second = 0;
	if (kind == "health" && values >> first)
		return std::make_shared<HealthPotion>(first);
	if (kind == "energy" && values >> first)
		return std::make_shared<EnergyPotion>(first);
	if (kind == "attack" && values >> first >> second)
		return std::make_shared<AttackPotion>(first, second);
	return nullptr; // неизвестный предмет
}