#ifndef GAME_TELEPORT_H_
#define GAME_TELEPORT_H_

#include "upgradable_ability.h"

//телепортация на свободную клетку в радиусе 5 клеток
//улучшение снижает стоимость
class Teleport : public UpgradableAbility {
public:
	int EnergyCost() const override;
	std::string Name() const override;
	AbilityTargetType TargetType() const override;

	bool CanUse(const Robot& user, const GameField& field,
			const std::vector<Robot>& robots,
			const AbilityTarget& target) const override;
	void Use(Robot& user, const GameField& field,
			std::vector<Robot>& robots,
			const AbilityTarget& target) const override;
};

#endif