#ifndef GAME_ABILITY_CHOICES_H_
#define GAME_ABILITY_CHOICES_H_

#include <vector>

#include "ability_factory.h"
#include "difficulty.h"
#include "event_log.h"
#include "robot.h"

//выбор новой способности при повышении ранга
class AbilityChoices {
public:
	//способности которых у робота ещё нет
	std::vector<int> LearnableKinds(const Robot& robot) const;

	std::vector<int> UpgradableIndices(const Robot& robot, const Difficulty& difficulty) const;

	bool HasChoice(const Robot& robot, const Difficulty& difficulty) const;

	bool Learn(Robot& robot, int ability_kind, EventLog& events) const;
	bool Upgrade(Robot& robot,int ability_index, const Difficulty& difficulty,
			EventLog& events) const;

private:
	AbilityFactory ability_factory_;
};

#endif