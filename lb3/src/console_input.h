#ifndef GAME_CONSOLE_INPUT_H_
#define GAME_CONSOLE_INPUT_H_

#include "game_action.h"
#include "key_bindings.h"

//ввод с клавиатуры
class ConsoleInput {
public:
	explicit ConsoleInput(const KeyBindings& key_bindings);

	bool ReadAction(GameAction& action);

	int ReadNumber();

	bool ReadCell(int& x, int& y);

	//true если ввод закончился
	bool IsClosed() const;

private:
	void SkipBadInput(); 

	const KeyBindings& key_bindings_;
};

#endif