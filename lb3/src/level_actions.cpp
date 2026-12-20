#include "level_actions.h"

void LevelActions::MoveRobot(Level& level, int robot_index, int dx, int dy, EventLog& events) const {
	Robot& robot = level.robots()[robot_index];
	bool by_player = robot_index == level.player_index();
	if (robot.IsMovementBlocked()) {
		events.Add(GameEventType::kMovementBlocked, by_player, 0);
		return;
	}

	int start_x = robot.x();
	int start_y = robot.y();
	std::vector<int> health_before = HealthOfAll(level);
	robot.Move(dx, dy, level.field(), level.robots());
	ReportHealthChange(level, health_before, by_player, events);

	//статусы накладывает каждая клетка через которую прошёл робот
	int x = start_x;
	int y = start_y;
	while (x != robot.x() || y != robot.y()) {
		x += dx;
		y += dy;
		ApplyCellStatuses(level, robot_index, x, y, events);
	}
}

bool LevelActions::UseAbility(Level& level, int robot_index, int ability_index,
		const AbilityTarget& target, EventLog& events) const {
	Robot& robot = level.robots()[robot_index];
	bool by_player = robot_index == level.player_index();
	int start_x = robot.x();
	int start_y = robot.y();
	std::vector<int> health_before = HealthOfAll(level); 

	if (!robot.UseAbility(ability_index, level.field(), level.robots(), target)) {
		return false;
	}
	ReportHealthChange(level, health_before, by_player, events);

	//после телепортации робот стоит на новой клетке
	if (robot.x() != start_x || robot.y() != start_y) {
		ApplyCellStatuses(level, robot_index, robot.x(), robot.y(), events);
	}
	return true;
}
void LevelActions::ApplyCellStatuses(Level& level, int robot_index, int x, int y,
		EventLog& events) const {
	Cell& cell = level.field().CellAt(x, y);
	int count =  cell.status_count();
	if (count > 0) {
		cell.ApplyStatusesTo(level.robots()[robot_index]);
		cell.RemoveRandomStatus();
		events.Add(GameEventType::kCellStatusesApplied, robot_index == 0, count);
	}
}


void LevelActions::ReportHealthChange(const Level& level, const std::vector<int>& health_before,
		bool by_player, EventLog& events) const {
	std::vector<int> health_after = HealthOfAll(level);
	// урон и лечение считаем отдельно, чтобы они не съедали друг друга
	int damage = 0, healing = 0;
	for (int i = 0; i < (int)health_before.size(); i++) {
		int diff = health_after[i] - health_before[i];
		if (diff < 0)
			damage += -diff;
		else
			healing += diff;
	}
	if (damage > 0)
		events.Add(GameEventType::kDamageDealt, by_player, damage);
	if (healing > 0)
		events.Add(GameEventType::kHealed, by_player, healing);
}

std::vector<int> LevelActions::HealthOfAll(const Level& level) const {
	std::vector<int> result;
	for (int i = 0; i < (int)level.robots().size(); i++)
		result.push_back(level.robots()[i].health());
	return result;
}