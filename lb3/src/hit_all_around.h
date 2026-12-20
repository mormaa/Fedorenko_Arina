#ifndef GAME_HIT_ALL_AROUND_H_
#define GAME_HIT_ALL_AROUND_H_	

#include "upgradable_ability.h"

//урон всем роботам рядом и перегрузка
//улучшение увеличивает радиус.
class HitAllAround : public UpgradableAbility {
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
	int Radius() const;
};

#endif