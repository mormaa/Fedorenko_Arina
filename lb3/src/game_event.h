#ifndef GAME_GAME_EVENT_H_
#define GAME_GAME_EVENT_H_

#include <string>

#include "game_event_type.h"

struct GameEvent {
	GameEventType type = GameEventType::kLevelStarted;  
	bool by_player = false; //true действие игрока, false врага
	int amount = 0;  //число: урон, номер уровня, ранг итд
	std::string name; //название способности, предмета или статуса
};

#endif