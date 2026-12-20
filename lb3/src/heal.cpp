#include "heal.h"

#include <algorithm>
#include <memory>

#include "gamefield.h"
#include "robot.h"
#include "shield.h"	

namespace {
	constexpr int kEnergyCost = 15;
	constexpr int kBaseHeal = 20;
	constexpr int kHealBonusPerLevel = 10;
}

int Heal::EnergyCost() const{
	return kEnergyCost;
}

std::string Heal::Name() const {
	return "Лечение";
}

AbilityTargetType Heal::TargetType() const {
	return AbilityTargetType::kNone;
}

int Heal::HealAmount() const {
	return kBaseHeal + kHealBonusPerLevel * UpgradeLevel();
}

//при полном здоровье лечить нечего
bool Heal::CanUse(const Robot& user, const GameField&,
		const std::vector<Robot>&, const AbilityTarget&) const {
	return user.health() < user.max_health();
}

void Heal::Use(Robot& user, const GameField&, std::vector<Robot>&,
		const AbilityTarget&) const {
	int overflow = std::max(user.health() + HealAmount() - user.max_health(), 0);
	user.Heal(HealAmount());
	if (overflow > 0) {
		user.ApplyStatus(std::make_unique<Shield>(overflow));
	}
}