#include "ability_choices.h"

#include <algorithm>
#include <string>

std::vector<int> AbilityChoices::LearnableKinds(const Robot& robot) const {
	std::vector<int> kinds;
	for (int kind = 0; kind < AbilityFactory::kAbilityCount; kind++)
		if (!ability_factory_.IsOwned(robot, kind))
			kinds.push_back(kind);
	return kinds;
}


std::vector<int> AbilityChoices::UpgradableIndices(const Robot& robot,
		const Difficulty& difficulty) const {
	std::vector<int> indices;
	if (difficulty.HasModifier(GameModifier::kNoAbilityUpgrades)) {
		return indices;
	}
	for (int index = 0; index < robot.ability_count(); ++index) {
		if (!robot.ability_at(index).IsMaxLevel()) {
			indices.push_back(index) ;
		}
	}
	return indices;
}

bool AbilityChoices::HasChoice(const Robot& robot, const Difficulty& difficulty) const {
	return !LearnableKinds(robot).empty() || !UpgradableIndices(robot, difficulty).empty();
}

bool AbilityChoices::Learn(Robot& robot,int ability_kind, EventLog& events) const {
	//такой способности ещё нет у робота
	if (ability_kind < 0 || ability_kind >= AbilityFactory::kAbilityCount || ability_factory_.IsOwned(robot, ability_kind))
		return false;
	robot.AddAbility(ability_factory_.Create(ability_kind));
	events.AddNamed(GameEventType::kAbilityLearned, ability_factory_.NameOf(ability_kind));
	return true;
}

bool AbilityChoices::Upgrade(Robot& robot, int ability_index, const Difficulty& difficulty,
		EventLog& events) const {
	std::vector<int> indices = UpgradableIndices(robot, difficulty);
	if (std::find(indices.begin(), indices.end(), ability_index) == indices.end()) {
		return false;
	}
	Ability& ability = robot.ability_at(ability_index);
	ability.Upgrade();
	events.AddNamed(GameEventType::kAbilityUpgraded, ability.Name());
	return true;
}