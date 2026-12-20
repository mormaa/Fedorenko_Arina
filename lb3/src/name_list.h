#ifndef GAME_NAME_LIST_H_
#define GAME_NAME_LIST_H_

#include <string>
#include <vector>

class NameList {
public:
	explicit NameList(const std::vector<std::string>& names);

	// Номер названия или -1, если такого названия нет.
	int IndexOf(const std::string& name) const;
	int size() const;

private:
	std::vector<std::string> names_;  
};

#endif