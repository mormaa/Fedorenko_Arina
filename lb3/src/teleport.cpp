#include "teleport.h"
#include "gamefield.h"
#include "robot.h"

#include <algorithm>

namespace {
	constexpr int kBaseEnergyCost = 30;
	constexpr int kEnergyDiscountPerLevel = 5;
	constexpr int kMinEnergyCost = 5;
	constexpr int kRange = 5 ;
}
int Teleport::EnergyCost() const{
	int cost = kBaseEnergyCost - kEnergyDiscountPerLevel * UpgradeLevel();
	return std::max(cost, kMinEnergyCost);
}

std::string Teleport::Name() const {
	return "Телепортация";
}

AbilityTargetType Teleport::TargetType() const {
	return AbilityTargetType::kCell;
}


bool Teleport::CanUse(const Robot& user, const GameField& field,
		const std::vector<Robot>& robots, const AbilityTarget& target) const {  
	if (!field.IsPassable(target.cell_x, target.cell_y)) {
		return false;
	}
	if (user.DistanceTo(target.cell_x, target.cell_y) > kRange) {
		return false;
	}
	for (const Robot& other : robots) {
		if (other.is_alive() && other.x() == target.cell_x && other.y() == target.cell_y) {
			return false;
		}
	}
	return true;
}

void Teleport::Use(Robot& user, const GameField& field,
		std::vector<Robot>&, const AbilityTarget& target) const {
	user.SetPosition(target.cell_x, target.cell_y, field);
}
