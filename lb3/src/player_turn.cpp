#include "player_turn.h"

#include <string>

PlayerTurn::PlayerTurn() : abilities_used_(0) {}

bool PlayerTurn::Move(Level& level, int dx, int dy, EventLog& events) const {
	if (dx == 0 && dy == 0)
		return false;
	actions_.MoveRobot(level, level.player_index(), dx, dy, events);
	return true;
}


bool PlayerTurn::UseAbility(Level& level, int ability_index, const AbilityTarget& target,
		const Difficulty& difficulty, EventLog& events) {
	Robot& player = level.player();
	if (ability_index >= player.ability_count())
		return false;
	// модификатор: только одна способность за ход
	if (difficulty.HasModifier(GameModifier::kOneAbilityPerTurn) && abilities_used_ > 0) {
		events.Add(GameEventType::kAbilityLimitReached);
		return false;
	}
	int cost = player.ability_at(ability_index).EnergyCost();
	if (player.energy() < cost) {
		events.Add(GameEventType::kNotEnoughEnergy, true, cost);
		return false;
	}
	if (actions_.UseAbility(level, level.player_index(), ability_index, target, events) == false) {
		events.Add(GameEventType::kAbilityFailed);
		return false;
	}
	abilities_used_++;
	return true;
}


bool PlayerTurn::UseItem(Level& level, int item_index, EventLog& events) const {
	Robot& player = level.player();
	Inventory* inventory = player.inventory();
	if (item_index >= inventory->count())
		return false;
	std::string name = inventory->item_at(item_index).Name();  
	inventory->UseItem(item_index, player);
	events.AddNamed(GameEventType::kItemUsed, name);
	return true;
}

void PlayerTurn::StartNewTurn() {
	abilities_used_ = 0;
}

int PlayerTurn::abilities_used() const {
	return abilities_used_;
}

void PlayerTurn::set_abilities_used(int count) {
	abilities_used_ = count;
}