#ifndef GAME_RANGED_ATTACK_H_
#define GAME_RANGED_ATTACK_H_

#include "upgradable_ability.h"

//дальний удар: урон одному роботу в радиусе 3 клеток и горение
//улучшение увеличивает урон
class RangedAttack : public UpgradableAbility {
public:
	int EnergyCost() const override;	
	std::string Name() const override;
	AbilityTargetType TargetType() const override ;

	bool CanUse(const Robot& user, const GameField& field,
			const std::vector<Robot>& robots,
			const AbilityTarget& target) const override;
	void Use(Robot& user, const GameField& field,
			std::vector<Robot>& robots,
			const AbilityTarget& target) const override;

private:
	int BonusDamage() const;
};

#endif