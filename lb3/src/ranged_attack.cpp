#include "ranged_attack.h"
#include "burn.h"
#include "gamefield.h"
#include "robot.h"

#include <memory>

namespace {
	constexpr int kEnergyCost = 25; 
	constexpr int kRange = 3;
	constexpr int kDamageBonusPerLevel = 10;
	constexpr int kBurnDuration = 2;
	constexpr int kBurnDamage = 3;
}

int RangedAttack::EnergyCost() const {
	return kEnergyCost;
}

std::string RangedAttack::Name() const {
	return "Дальний удар";
}

AbilityTargetType RangedAttack::TargetType() const {
	return AbilityTargetType::kRobot;
}


int RangedAttack::BonusDamage() const {
	return kDamageBonusPerLevel * UpgradeLevel();
}


bool RangedAttack::CanUse(const Robot& user, const GameField&,
		const std::vector<Robot>& robots, const AbilityTarget& target) const {
	if (target.robot_index < 0 || target.robot_index >= static_cast<int>(robots.size())) {
		return false;
	}
	const Robot& victim = robots[target.robot_index];
	return &victim != &user && victim.is_alive() &&	
			user.DistanceTo(victim.x(), victim.y()) <= kRange;
}

void RangedAttack::Use(Robot& user, const GameField&,
		std::vector<Robot>& robots, const AbilityTarget& target) const {
	Robot& victim = robots[target.robot_index];
	DealDamage(user, victim, user.attack() + BonusDamage());
	if (victim.is_alive()) {
		victim.ApplyStatus(std::make_unique<Burn>(kBurnDuration, kBurnDamage));
	}
}