#ifndef GAME_COMMAND_H_
#define GAME_COMMAND_H_

#include "ability_target.h"
#include "command_type.h"

//игровая команда которую игра получает от игрока
class Command {
public:
	Command();
	Command(CommandType type, int index);
	Command(CommandType type, int index, const AbilityTarget& target); 
	Command(CommandType type, int dx, int dy);

	CommandType type() const;
	int index() const;
	int dx() const;
	int dy() const;
	const AbilityTarget& target() const;

private:
	CommandType type_ ;
	int index_;
	int dx_;
	int dy_;
	AbilityTarget target_;
};

#endif