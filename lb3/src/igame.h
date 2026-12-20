#ifndef GAME_IGAME_H_
#define GAME_IGAME_H_

#include <vector>

#include "command.h"
#include "difficulty.h"
#include "game_event.h"
#include "game_state.h"
#include "level.h"
#include "level_mode.h"

//интерфейс игры
class IGame {
public:
	virtual ~IGame() = default;

	//начинает новую игру с первого уровня
	virtual void Start() = 0;

	//продолжает игру с сохранённого уровня	
	virtual bool Restore(int level_number, int abilities_used, Level level) = 0;

	//выполняет команду игрока
	virtual bool Execute(const Command& command) = 0;

	//отдает события которые произошли с прошлого вызова
	virtual std::vector<GameEvent> TakeEvents() = 0;

	virtual GameState state() const = 0;
	virtual bool IsFinished() const = 0;
	virtual const Level& level() const = 0;
	virtual int level_number() const = 0;
	virtual LevelMode mode() const = 0;
	virtual const Difficulty& difficulty() const = 0;
	virtual int abilities_used_this_turn() const = 0;

	//варианты выбора после повышения ранга
	virtual std::vector<int> LearnableAbilities() const = 0;
	virtual std::vector<int> UpgradableAbilities() const = 0;
};

#endif