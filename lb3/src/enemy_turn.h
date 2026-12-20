#ifndef GAME_ENEMY_TURN_H_
#define GAME_ENEMY_TURN_H_

#include "event_log.h"
#include "level.h"
#include "level_actions.h"

//ход врагов и применяет способность если хватает энергии
class EnemyTurn {
public:
	void Run(Level& level,  EventLog& events) const;

private:
	void MoveEnemy(Level& level, int enemy_index, EventLog& events) const;
	void UseEnemyAbility(Level& level, int enemy_index, EventLog& events) const;

	LevelActions actions_ ;
};

#endif