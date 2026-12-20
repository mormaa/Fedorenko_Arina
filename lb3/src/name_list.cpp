#include "name_list.h"

NameList::NameList(const std::vector<std::string>& names) : names_(names) {}	

int NameList::IndexOf(const std::string& name) const {
	for (int i = 0; i < size(); i++)
		if (names_[i] == name)
			return i;
	return -1;
}


int NameList::size() const {
	return names_.size();
}