#ifndef GAME_GAME_SAVER_H_
#define GAME_GAME_SAVER_H_

#include <ostream>
#include <string>

#include "difficulty.h"  
#include "igame.h"
#include "level_text.h"

//записывает состояние игры в файл сохранения
class GameSaver {
public:
	//false если файл не удалось записать
	bool Save(const IGame& game, const std::string& path) const;

private:
	void WriteDifficulty(std::ostream& output, const Difficulty& difficulty) const;

	LevelText level_text_;
};  

#endif