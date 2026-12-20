#ifndef GAME_ITEM_TEXT_H_
#define GAME_ITEM_TEXT_H_

#include <memory>
#include <sstream>
#include <string>

#include "item.h"

//текстовая запись предметов для файло
class ItemText {
public:
	std::string Write(const Item& item) const;

	//возвращает nullptr если запись неверная
	std::shared_ptr<const Item> Read(std::istringstream& values) const;
};

#endif
