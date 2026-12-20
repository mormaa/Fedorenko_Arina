#ifndef GAME_HEAL_H_
#define GAME_HEAL_H_

#include "upgradable_ability.h"

//лечение сверх максимума превращается в щит, а лучшение увеличивает лечение
class Heal : public UpgradableAbility {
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

private:
	int HealAmount() const;
};	

#endif