#include "turn_end.h"

#include <memory>
#include <string>
#include <utility>

void TurnEnd::Run(Level& level, const Difficulty& difficulty, EventLog& events) const {
	if (difficulty.HasModifier(GameModifier::kRandomStatusEachTurn) && level.player().is_alive())
		ApplyRandomStatusToPlayer(level, events);

	for (Robot& robot : level.robots()) {
		if (!robot.is_alive())
			continue;
		robot.OnTurnEnd() ;
		if (robot.is_alive())
			robot.set_energy(robot.energy() + 5);
		robot.ResetSpeed();
	}
}

void TurnEnd::ApplyRandomStatusToPlayer(Level& level, EventLog& events) const {
	std::unique_ptr<Status> status = status_factory_.CreateRandom();
	std::string name = status->Name();
	level.player().ApplyStatus(std::move(status));
	events.AddNamed(GameEventType::kRandomStatusApplied, name);
}