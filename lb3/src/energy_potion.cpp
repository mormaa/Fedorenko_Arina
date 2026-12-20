#include "energy_potion.h"
#include "robot.h"

#include <algorithm>

EnergyPotion::EnergyPotion(int amount) : amount_(std::max(amount, 0)){}

std::string EnergyPotion::Name() const {
	return "Зелье энергии";
}
void EnergyPotion::Use(Robot& user) const {
	user.set_energy(user.energy() + amount_);
}

int EnergyPotion::amount() const {
	return amount_;
}