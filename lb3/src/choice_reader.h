#ifndef GAME_CHOICE_READER_H_
#define GAME_CHOICE_READER_H_

#include "console_input.h"
#include "renderer.h"

//читает номер варианта в меню
class ChoiceReader {
public:
	ChoiceReader(const IRenderer& renderer, ConsoleInput& input);

	int Read(int max_choice); 

private:
	const IRenderer& renderer_;
	ConsoleInput& input_;
};

#endif