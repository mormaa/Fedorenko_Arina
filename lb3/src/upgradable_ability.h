#ifndef GAME_UPGRADABLE_ABILITY_H_
#define GAME_UPGRADABLE_ABILITY_H_

#include "ability.h"

class UpgradableAbility : public Ability {
public:
	UpgradableAbility();

	int UpgradeLevel() const override;
	bool IsMaxLevel() const override;	
	void Upgrade() override;

protected:
	//наносит урон и начисляет атакующему опыт если жертва погибла
	void DealDamage(Robot& attacker, Robot& victim, int damage) const;

private:
	int upgrade_level_;	
};

#endif