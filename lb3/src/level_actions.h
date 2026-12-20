#ifndef GAME_LEVEL_ACTIONS_H_
#define GAME_LEVEL_ACTIONS_H_

#include <vector>

#include "ability_target.h"
#include "event_log.h"
#include "level.h"

//здесь клетки накладывают статусы и записываются события
class LevelActions {
public:
	void MoveRobot(Level& level, int robot_index, int dx, int dy, EventLog& events) const;

	bool UseAbility(Level& level, int robot_index, int ability_index,
			const AbilityTarget& target, EventLog& events) const; 

private:
	//клетка накладывает свои статусы на робота и теряет один из них
	void ApplyCellStatuses(Level& level, int robot_index, int x, int y, EventLog& events) const;

	//записывает события об уроне и лечении: сравнивает здоровье
	// каждого робота до действия и после него
	void ReportHealthChange(const Level& level, const std::vector<int>& health_before,
			bool by_player, EventLog& events) const;

	std::vector<int> HealthOfAll(const Level& level) const;
};

#endif