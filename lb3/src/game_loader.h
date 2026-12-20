#ifndef GAME_GAME_LOADER_H_
#define GAME_GAME_LOADER_H_

#include <memory>
#include <string>

#include "difficulty.h"
#include "game_builder.h"
#include "igame.h"
#include "level_text.h"
#include "text_line_reader.h"

//читает игру из файла сохранения и проверяет данные
class GameLoader {
public:
	explicit GameLoader(const GameBuilder& builder) ;
	//возвращает новую игру или nullptr, если файла нет или данные неверные
	//текущая игра при этом никак не меняется
	std::unique_ptr<IGame> Load(const std::string& path) const;

private:
	bool ReadMode(TextLineReader& reader, LevelMode& mode) const;
	bool ReadDifficulty(TextLineReader& reader, Difficulty& difficulty) const;
	bool ReadNumber(TextLineReader& reader, const std::string& key, int min_value,
			int& number) const;

	const GameBuilder& builder_;
	LevelText level_text_;
};

#endif