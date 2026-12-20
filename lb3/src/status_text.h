#ifndef GAME_STATUS_TEXT_H_
#define GAME_STATUS_TEXT_H_

#include <memory>
#include <sstream>
#include <string>

#include "item_text.h"
#include "status.h"

//текстовая запись статусов для файлов
class StatusText {
public:
	std::string Write(const Status& status) const;

	// Возвращает nullptr, если запись неверная.
	std::unique_ptr<Status> Read(std::istringstream& values) const;

private:
	ItemText item_text_;
};

#endif