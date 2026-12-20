#ifndef GAME_GAME_BUILDER_H_
#define GAME_GAME_BUILDER_H_

#include <memory>
#include <string>

#include "difficulty.h"
#include "igame.h"
#include "level_mode.h"

//создаёт игру по выбранному режиму
class GameBuilder {
public:
	//сколько уровней в режиме случайных уровней
	static constexpr int kRandomLevelCount = 3;

	explicit GameBuilder(const std::string& levels_file_path);

	//возвращает nullptr если файл уровней не найден или содержит ошибки
	std::unique_ptr<IGame> Create(LevelMode mode, const Difficulty& difficulty) const;

private:
	std::string levels_file_path_;
};  

#endif