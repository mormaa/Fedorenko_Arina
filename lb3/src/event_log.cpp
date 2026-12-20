#include "event_log.h"

#include <utility>

void EventLog::Add(GameEventType type){
	GameEvent event;
	event.type = type;
	events_.push_back(event); 
}
void EventLog::Add(GameEventType type, bool by_player, int amount) {
	GameEvent event;
	event.type = type;
	event.by_player = by_player; 
	event.amount = amount;
	events_.push_back(event);  
}

void EventLog::AddNamed(GameEventType type, const std::string& name){
	GameEvent event;
	event.type = type; 
	event.name = name; 
	events_.push_back(event);
}

std::vector<GameEvent> EventLog::TakeAll() {
	std::vector<GameEvent> taken = std::move(events_);
	events_.clear();
	return taken;
}
