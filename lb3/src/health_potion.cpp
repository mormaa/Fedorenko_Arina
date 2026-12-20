#include "health_potion.h"

#include <algorithm>

#include "robot.h"

HealthPotion::HealthPotion(int amount) : amount_(std::max(amount, 0)) {}

std::string HealthPotion::Name() const {
	return "Зелье здоровья";
}

void HealthPotion::Use(Robot& user) const {	
	user.Heal(amount_);
}


int HealthPotion::amount() const {
	return amount_ ;
}