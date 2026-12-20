#ifndef GAME_KEY_BINDINGS_H_
#define GAME_KEY_BINDINGS_H_  

#include <string>
#include <vector>

#include "game_action.h"
#include "name_list.h"
#include "notice.h"

//какая клавиша за какое действие отвечает
//читается из файла, при ошибке остается управление по умолчанию
class KeyBindings {
public:
	//создает управление по умолчанию
	KeyBindings();

	//формат строки файла: клавиша действие
	bool LoadFromFile(const std::string& path, Notice& problem);

	//false, если на клавишу не назначено действие.
	bool FindAction(char key, GameAction& action) const;
	char KeyFor(GameAction action) const ;

private:
	//добавляет одну строку файла в новую раскладку
	bool AddBinding(const std::string& key_text, const std::string& action_name,
			std::vector<char>& keys, Notice& problem) const;

	NameList action_names_;
	std::vector<char> keys_;  //keys_[?] -клавиша
};

#endif