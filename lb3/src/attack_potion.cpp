#include "attack_potion.h"
#include "attack_boost.h"
#include "robot.h"

#include <algorithm>
#include <memory>

AttackPotion::AttackPotion(int bonus,int turns)
		: bonus_(std::max(bonus, 0)), turns_(std::max(turns, 1)) {}

std::string AttackPotion::Name() const {
	return "Зелье силы";
}


void AttackPotion::Use(Robot& user) const {
	user.ApplyStatus(std::make_unique<AttackBoost>(bonus_, turns_));
}

int AttackPotion::bonus() const {
	return bonus_;
}


int AttackPotion::turns() const {
	return turns_;
}