#ifndef GAME_LEVEL_TEXT_H_
#define GAME_LEVEL_TEXT_H_

#include <ostream>
#include <vector>

#include "level.h"
#include "robot_text.h"
#include "status_text.h"
#include "text_line_reader.h"

// Текстовая запись уровня
class LevelText {
public:
	//уровень целиком
	void Write(std::ostream& output, const Level& level) const;
	bool Read(TextLineReader& reader, Level& level) const;

	//создает уровень нужного размера и читает клетки поля
	bool ReadField(TextLineReader& reader, Level& level) const;
	bool ReadFactories(TextLineReader& reader, Level& level) const;

private:
	void WriteField(std::ostream& output, const GameField& field) const;
	void WriteCellStatuses(std::ostream& output, const GameField& field) const;
	void WriteFactories(std::ostream& output, const std::vector<Factory>& factories) const;
	void WriteRobots(std::ostream& output, const std::vector<Robot>& robots) const;

	bool ReadRows(TextLineReader& reader, GameField& field) const;
	bool ReadCellStatuses(TextLineReader& reader, GameField& field) const;
	bool ReadRobots(TextLineReader& reader, Level& level) const;

	StatusText status_text_;
	RobotText robot_text_;
};

#endif