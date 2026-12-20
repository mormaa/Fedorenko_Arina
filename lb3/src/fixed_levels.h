#ifndef GAME_FIXED_LEVELS_H_
#define GAME_FIXED_LEVELS_H_

#include <string>
#include <vector>

#include "enemy_builder.h"
#include "level.h"
#include "level_mode.h"
#include "level_text.h"
#include "robot.h"
#include "text_line_reader.h"

//уровни читаются из файла
class FixedLevels {
public:
	FixedLevels(const std::string& path, int enemy_rank_bonus);

	//false если файла нет или в нём есть ошибка
	bool IsValid() const;

	bool HasLevel(int level_number) const;
	Level CreateLevel(int level_number, Robot player) const;
	LevelMode mode() const;

private:
	//делит файл на тексты уровней между строками level и end
	bool ReadLevelTexts(const std::string& path);
	bool AllLevelsCorrect() const;

	bool ParseLevel(const std::string& level_text, Robot player, Level& level) const;
	bool ReadHero(TextLineReader& reader, Robot player, Level& level) const;
	bool ReadEnemies(TextLineReader& reader, Level& level) const;

	std::vector<std::string> level_texts_;
	EnemyBuilder enemy_builder_;
	LevelText level_text_;  
	bool valid_;
};

#endif