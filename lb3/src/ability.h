#ifndef GAME_ABILITY_H_
#define GAME_ABILITY_H_

#include <string>
#include <vector>

#include "ability_target.h"
#include "ability_target_type.h"

class Robot;
class GameField;

//интерфейс способности робота
class Ability {
public:
	virtual ~Ability() = default;

	virtual int EnergyCost() const = 0;
	virtual std::string Name() const = 0 ;
	virtual AbilityTargetType TargetType() const = 0;

	virtual int UpgradeLevel() const = 0;
	virtual bool IsMaxLevel() const = 0;
	virtual void Upgrade() = 0;

	//проверяет цель и условия
	virtual bool CanUse(const Robot& user, const GameField& field,
			const std::vector<Robot>& robots,
			const AbilityTarget& target) const = 0;

	//применяет эффект
	virtual void Use(Robot& user, const GameField& field, 
			std::vector<Robot>& robots,
			const AbilityTarget& target) const = 0;
};

#endif