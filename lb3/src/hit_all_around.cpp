#include "hit_all_around.h"

#include <memory>

#include "gamefield.h"
#include "overload.h"
#include "robot.h"

namespace {
	constexpr int kEnergyCost = 20;
	constexpr int kBaseRadius = 1;
}

int HitAllAround::EnergyCost() const {
	return kEnergyCost;
}

std::string HitAllAround::Name() const {
	return "Удар вокруг";
}

AbilityTargetType HitAllAround::TargetType() const {
	return AbilityTargetType::kNone;
}

int HitAllAround::Radius() const {
	return kBaseRadius + UpgradeLevel();
}

bool HitAllAround::CanUse(const Robot&, const GameField&,
		const std::vector<Robot>&, const AbilityTarget&) const {
	return true;
}

void HitAllAround::Use(Robot& user, const GameField&,
		std::vector<Robot>& robots, const AbilityTarget&) const {
	for (Robot& other : robots) {
		if (&other == &user || !other.is_alive()) {
			continue;
		}
		if (user.DistanceTo(other.x(), other.y()) > Radius()){
			continue;
		}
		DealDamage(user, other, user.attack());
		if (other.is_alive()) {
			other.ApplyStatus(std::make_unique<Overload>());
		}
	}
}