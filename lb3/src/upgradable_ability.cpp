#include "upgradable_ability.h"
#include "robot.h"

namespace {
	constexpr int kMaxUpgradeLevel = 3;
	constexpr int kExperiencePerKill = 20;
}

UpgradableAbility::UpgradableAbility() : upgrade_level_(0) {}

int UpgradableAbility::UpgradeLevel() const {
	return upgrade_level_;
}

bool UpgradableAbility::IsMaxLevel() const {
	return upgrade_level_ >= kMaxUpgradeLevel;
}

void UpgradableAbility::Upgrade() {
	if (!IsMaxLevel()) {
		++upgrade_level_;
	}
}
void UpgradableAbility::DealDamage(Robot& attacker, Robot& victim, int damage) const {
	victim.TakeDamage(damage);
	if (!victim.is_alive()) {
		attacker.AddExp(kExperiencePerKill);
	}
}
