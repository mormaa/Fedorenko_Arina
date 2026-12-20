#ifndef GAME_COMMAND_READER_H_
#define GAME_COMMAND_READER_H_

#include <string>
#include <vector>

#include "ability_factory.h"
#include "choice_reader.h"
#include "command.h"
#include "console_input.h"
#include "igame.h"
#include "renderer.h"

//собирает игровую команду: цель способности, номер предмета, выбор способности
class CommandReader {
public:
	CommandReader(const IRenderer& renderer, ConsoleInput& input);

	bool ReadStartingAbility(Command& command);
	bool ReadRankUpChoice(const IGame& game, Command& command);
	bool ReadAbilityUse(const Level& level, int ability_index, Command& command);
	bool ReadItemUse(const Level& level, Command& command);  

private:
	bool ReadTarget(const Level& level, const Ability& ability, AbilityTarget& target);
	std::vector<std::string> AbilityNames(const std::vector<int>& ability_kinds) const;

	const IRenderer& renderer_;
	ConsoleInput& input_;
	ChoiceReader choice_reader_;
	AbilityFactory ability_factory_;
};

#endif