#include "fixed_levels.h"

#include <fstream>
#include <sstream>
#include <utility>

using namespace std;

FixedLevels::FixedLevels(const string& path, int enemy_rank_bonus)
		: enemy_builder_(enemy_rank_bonus), valid_(false) {
	valid_ = ReadLevelTexts(path) && AllLevelsCorrect();
}

bool FixedLevels::IsValid() const {
	return valid_;
}

bool FixedLevels::HasLevel(int level_number) const {
	return level_number >= 1 && level_number <= (int)level_texts_.size();
}

Level FixedLevels::CreateLevel(int level_number, Robot player) const {
	Level level;
	ParseLevel(level_texts_[level_number - 1], move(player), level);
	return level;
}

LevelMode FixedLevels::mode() const {
	return LevelMode::kFixed;
}

//каждый уровень записан между строками level и end
bool FixedLevels::ReadLevelTexts(const string& path) {
	ifstream file(path);
	if (!file.is_open())
		return false;
	TextLineReader reader(file);
	istringstream words;
	string text;
	while (reader.ReadLine(words)) {
		string word;
		words >> word;
		if (word == "level") {
			text = "";
		} else if (word == "end") {
			level_texts_.push_back(text);
		} else {
			text += words.str() + "\n";
		}
	}
	return level_texts_.size() > 0;
}

//проверяем все уровни сразу
bool FixedLevels::AllLevelsCorrect() const {
	for (int i = 0; i < (int)level_texts_.size(); i++) {
		Level test_level;
		Robot test_hero(1, 0, 0, 1) ;
		if (!ParseLevel(level_texts_[i], move(test_hero), test_level))
			return false;
	}
	return true;
}

//порядок частей уровня: поле, заводы, игрок, враги
bool FixedLevels::ParseLevel(const string& level_text, Robot player, Level& level) const {
	istringstream input(level_text) ;
	TextLineReader reader(input);
	if (!level_text_.ReadField(reader, level))
		return false;
	if (!level_text_.ReadFactories(reader, level))
		return false;
	if (!ReadHero(reader, move(player), level))
		return false;
	return ReadEnemies(reader, level);
}

bool FixedLevels::ReadHero(TextLineReader& reader, Robot player, Level& level) const {
	istringstream line;
	int x, y;
	if (!reader.ReadKeyLine("hero", line) || !(line >> x >> y))
		return false;
	if (!player.SetPosition(x, y, level.field()))
		return false;
	level.robots().push_back(move(player));
	return true;
}

bool FixedLevels::ReadEnemies(TextLineReader& reader, Level& level) const {
	istringstream line;
	int count;
	if (!reader.ReadKeyLine("enemies", line) || !(line >> count))
		return false;
	for (int i = 0; i < count; i++) {
		int x, y, rank;
		if (!reader.ReadKeyLine("enemy", line) || !(line >> x >> y >> rank))
			return false;
		if (!level.field().IsPassable(x, y) || level.IsCellOccupied(x, y))
			return false;
		Robot enemy = enemy_builder_.Create(rank);
		enemy.SetPosition(x, y, level.field());
		level.robots().push_back(move(enemy));
	} 
	return true;
}