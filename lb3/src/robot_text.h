#ifndef GAME_ROBOT_TEXT_H_
#define GAME_ROBOT_TEXT_H_

#include <ostream>

#include "ability_factory.h"
#include "item_text.h"
#include "level.h"
#include "robot.h"
#include "status_text.h"
#include "text_line_reader.h"

//текстовая запись робота для файла сохранения
class RobotText {
public:
	void Write(std::ostream& output, const Robot& robot) const;

	//читает робота, проверяет данные и добавляет робота в уровень
	bool Read(TextLineReader& reader, Level& level, bool is_player) const;

private:
	void WriteAbilities(std::ostream& output, const Robot& robot) const;
	void WriteStatuses(std::ostream& output, const Robot& robot) const;
	void WriteItems(std::ostream& output, const Robot& robot) const;

	bool ReadAbilities(TextLineReader& reader, Robot& robot) const;
	bool ReadStatuses(TextLineReader& reader, Robot& robot) const;
	bool ReadItems(TextLineReader& reader, Robot& robot) const;

	AbilityFactory ability_factory_;
	StatusText status_text_;
	ItemText item_text_ ;
};

#endif