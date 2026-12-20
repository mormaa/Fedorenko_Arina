#ifndef GAME_TURN_END_H_
#define GAME_TURN_END_H_

#include "difficulty.h"
#include "event_log.h" 
#include "level.h"
#include "status_factory.h"

class TurnEnd {
public:
	void Run(Level& level, const Difficulty& difficulty, EventLog& events) const;

private:
	void ApplyRandomStatusToPlayer(Level& level, EventLog& events) const;

	StatusFactory status_factory_;
};

#endif