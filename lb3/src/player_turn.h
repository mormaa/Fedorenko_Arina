#ifndef GAME_PLAYER_TURN_H_
#define GAME_PLAYER_TURN_H_

#include "ability_target.h"
#include "difficulty.h"
#include "event_log.h"
#include "level.h"
#include "level_actions.h"

class PlayerTurn {
public:
	PlayerTurn();

	bool Move(Level& level, int dx, int dy, EventLog& events) const;
	bool UseAbility(Level& level, int ability_index, const AbilityTarget& target, 
			const Difficulty& difficulty, EventLog& events);
	bool UseItem(Level& level, int item_index, EventLog& events) const;

	//счетчик способностей обнуляется
	void StartNewTurn();

	int abilities_used() const;
	void set_abilities_used(int count);

private:
	LevelActions actions_;
	int abilities_used_;  //сколько раз за этот ход применены способности
};

#endif