#ifndef GAME_EVENT_LOG_H_
#define GAME_EVENT_LOG_H_  

#include <string>
#include <vector>

#include "game_event.h"

//список событий которые произошли с прошлого показа
class EventLog {
public:
	void Add(GameEventType type);
	void Add(GameEventType type, bool by_player, int amount);
	void AddNamed(GameEventType type, const std::string& name);

	//отдаёт все накопленные события и очищает список
	std::vector<GameEvent> TakeAll();

private:
	std::vector<GameEvent> events_;
};

#endif
