#include "level_text.h"

#include <cctype>
#include <memory> 
#include <sstream>
#include <string>
#include <utility>	

using namespace std;

void LevelText::Write(ostream& output, const Level& level) const {
	WriteField(output, level.field());
	WriteFactories(output, level.factories());
	WriteRobots(output, level.robots());	
}

bool LevelText::Read(TextLineReader& reader, Level& level) const{
	return ReadField(reader, level) && ReadFactories(reader, level) && ReadRobots(reader, level);
}

void LevelText::WriteField(ostream& output, const GameField& field) const {
	output << "field " << field.width() << " " << field.height() << "\n";
	for (int y = 0; y < field.height(); y++) {
		output << "row "; 
		for (int x = 0; x < field.width(); x++)
			output << field.CostXY(x, y);
		output << "\n";
	}
	WriteCellStatuses(output, field);
}

void LevelText::WriteCellStatuses(ostream& output, const GameField& field) const {
	vector<string> lines;
	for (int y = 0; y < field.height(); y++) {
		for (int x = 0; x < field.width(); x++) {
			const Cell& cell = field.CellAt(x, y);
			for (int i = 0; i < cell.status_count(); i++) {
				string line = "cell_status " + to_string(x) + " " + to_string(y) + " ";
				line += status_text_.Write(*cell.status_at(i));
				lines.push_back(line);
			}
		}
	}
	output << "cell_statuses " << lines.size() << "\n";
	for (int i = 0; i < (int)lines.size(); i++)
		output << lines[i] << "\n";
}

void LevelText::WriteFactories(ostream& output, const vector<Factory>& factories) const {
	output << "factories " << factories.size() << "\n";
	for (const Factory& factory : factories) {
		output << "factory " << factory.x() << " " << factory.y() << " " << factory.period() << " "
				<< factory.turns_since_spawn() << "\n";
	}
}

void LevelText::WriteRobots(ostream& output, const vector<Robot>& robots) const {
	int alive = 0;
	for (const Robot& robot : robots)
		if (robot.is_alive())
			alive++;
	output << "robots " << alive << "\n";
	for (const Robot& robot : robots)
		if (robot.is_alive())
			robot_text_.Write(output, robot);
}

bool LevelText::ReadField(TextLineReader& reader, Level& level) const {
	istringstream line;
	int width, height;
	if (!reader.ReadKeyLine("field", line) || !(line >> width >> height))
		return false;
	if (width < GameField::kMinSize || width > GameField::kMaxSize || height < GameField::kMinSize ||
			height > GameField::kMaxSize)
		return false;
	level = Level(width, height);
	return ReadRows(reader, level.field()) && ReadCellStatuses(reader, level.field());
}

bool LevelText::ReadRows(TextLineReader& reader, GameField& field) const {
	istringstream line;
	for (int y = 0; y < field.height(); y++) {
		string row;
		if (!reader.ReadKeyLine("row", line) || !(line >> row) || (int)row.size() != field.width())
			return false;
		for (int x = 0; x < field.width(); x++) {
			if (!isdigit(row[x]))
				return false;
			int cost = row[x] - '0';
			if (cost == 0)
				field.SetWall(x, y);
			else
				field.SetCost(x, y, cost);
		}
	}
	return true ;
}


bool LevelText::ReadCellStatuses(TextLineReader& reader, GameField& field) const {
	istringstream line;
	int count = 0;
	if (!reader.ReadKeyLine("cell_statuses", line) || !(line >> count))
		return false;
	for (int i = 0; i < count; i++) {
		int x, y;
		if (!reader.ReadKeyLine("cell_status", line) || !(line >> x >> y))
			return false;
		// на клетке может лежать не больше двух статусов
		if (!field.IsPassable(x, y) || field.CellAt(x, y).status_count() >= 2)
			return false;
		unique_ptr<Status> status = status_text_.Read(line);
		if (!status)
			return false;
		field.CellAt(x, y).AddStatus(move(status));
	}
	return true;
}

//с последнего создания врага прошло 0 ходов. клетки завода становятся стенами
bool LevelText::ReadFactories(TextLineReader& reader, Level& level) const {
	istringstream line;
	int count = 0;
	if (!reader.ReadKeyLine("factories", line) || !(line >> count))
		return false;
	GameField& field = level.field();
	for (int i = 0; i < count; i++) {
		int x, y, period, turns;
		if (!reader.ReadKeyLine("factory", line) || !(line >> x >> y >> period >> turns))
			return false;
		// завод 2 на 2 должен целиком помещаться на поле
		if (!field.InField(x, y) || !field.InField(x + 1, y + 1))
			return false;
		field.SetWall(x, y);
		field.SetWall(x + 1, y);
		field.SetWall(x, y + 1);
		field.SetWall(x + 1, y + 1);
		level.factories().push_back(Factory(x, y, period, turns));
	}
	return true;
}

bool LevelText::ReadRobots(TextLineReader& reader, Level& level) const {
	istringstream line;
	int count = 0;
	if (!reader.ReadKeyLine("robots", line) || !(line >> count) || count < 1)
		return false;
	for (int i = 0; i < count; i++) {
		//первым всегда идет игрок
		if (!robot_text_.Read(reader, level, i == 0))
			return false;
	}
	return level.player().is_friendly();
}