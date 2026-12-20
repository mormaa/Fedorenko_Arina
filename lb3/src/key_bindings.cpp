#include "key_bindings.h"
#include "text_line_reader.h"

#include <fstream>
#include <sstream>

using namespace std;

KeyBindings::KeyBindings()
		: action_names_({"move_up", "move_down", "move_left", "move_right",
				"ability1", "ability2", "ability3", "ability4",
				"item", "view", "save", "load", "quit"}),
		keys_({'w', 's', 'a', 'd', '1', '2', '3', '4', 'i', 'v', 'z', 'x', 'q'}) {}

//если в файле ошибка остаётся старое управление
bool KeyBindings::LoadFromFile(const string& path, Notice& problem) {
	ifstream file(path);
	if (!file.is_open()) {
		problem = Notice::kControlsFileMissing;
		return false;
	}
	TextLineReader reader(file);
	istringstream words;
	vector<char> new_keys(action_names_.size(),0); // 0 значит клавиша ещё не назначена

	while (reader.ReadLine(words)) {
		string key, action;
		if (!(words >> key >> action)) {
			problem = Notice::kControlsBadLine;
			return false;
		}
		if (!AddBinding(key, action, new_keys, problem))
			return false;
	}

	for (int i = 0; i < (int)new_keys.size(); i++) {
		if (new_keys[i] == 0) {
			problem = Notice::kControlsActionMissing;
			return false;
		}
	}
	keys_ = new_keys;
	return true;
}

bool KeyBindings::AddBinding(const string& key_text, const string& action_name, vector<char>& keys,
		Notice& problem) const {
	int action = action_names_.IndexOf(action_name);
	if (action == -1) {
		problem = Notice::kControlsUnknownAction;
		return false;
	}
	if (keys[action] != 0) {
		problem = Notice::kControlsActionRepeated;
		return false;
	}
	char key = key_text[0];
	for (char used : keys) {
		if (used == key) {
			problem = Notice::kControlsKeyRepeated;
			return false;
		}
	}
	keys[action] = key;
	return true;
}

bool KeyBindings::FindAction(char key, GameAction& action) const {
	for (int i = 0; i < (int)keys_.size(); i++) {
		if (keys_[i] == key) {
			action = (GameAction)i;
			return true;
		}
	}
	return false;
}

char KeyBindings::KeyFor(GameAction action) const {
	return keys_[(int)action];
}