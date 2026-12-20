#include "enemy_turn.h"

#include <cstdlib>

void EnemyTurn::Run(Level& level, EventLog& events) const {
	events.Add(GameEventType::kEnemiesTurnStarted);
	for (int i = 1; i < (int)level.robots().size(); i++) {
		if (!level.player().is_alive())
			return;
		if (!level.robots()[i].is_alive())
			continue;
		MoveEnemy(level, i, events);
		if (level.robots()[i].is_alive())
			UseEnemyAbility(level, i, events);
	}
}  

void EnemyTurn::MoveEnemy(Level& level, int enemy_index, EventLog& events) const{
	const Robot& enemy = level.robots()[enemy_index];
	const Robot& player = level.player();
	int dx = 0, dy = 0;
	if (rand() % 2 == 0) {
		//враг идет к игроку
		int dist_x = player.x() - enemy.x();
		int dist_y = player.y() - enemy.y();
		if(abs(dist_x) > abs(dist_y))
			dx = dist_x > 0 ? 1 : -1;
		else
			dy = dist_y > 0 ? 1 : -1;
	} else {
		//иначе на рандом
		int direction = rand() % 4;
		if (direction == 0)
			dy = -1;
		else if (direction == 1)
			dy = 1;
		else if (direction == 2)
			dx = -1;
		else
			dx = 1;
	}
	actions_.MoveRobot(level, enemy_index, dx, dy, events);
}

void EnemyTurn::UseEnemyAbility(Level& level, int enemy_index, EventLog& events) const {
	const Robot& enemy = level.robots()[enemy_index];
	if (enemy.ability_count() == 0)
		return;
	const Ability& ability = enemy.ability_at(0);
	if (enemy.energy() < ability.EnergyCost())
		return;
	AbilityTarget target;
	if (ability.TargetType() == AbilityTargetType::kCell) {
		//телепорт на случайную клетку не дальше 2 клеток от врага
		target.cell_x = enemy.x() + rand() % 5 - 2;
		target.cell_y = enemy.y() + rand() % 5 - 2;
	} else if (ability.TargetType() == AbilityTargetType::kRobot){
		target.robot_index = 0;
	}
	actions_.UseAbility(level, enemy_index, 0, target, events);
}