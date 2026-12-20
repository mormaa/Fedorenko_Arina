#ifndef GAME_GENERATED_LEVELS_H_
#define GAME_GENERATED_LEVELS_H_

#include "level.h"
#include "random_level_generator.h"
#include "robot.h"

//уровни создаются генератором
class GeneratedLevels {
public:
	explicit GeneratedLevels(int enemy_rank_bonus);

	Level CreateLevel(int level_number, Robot player) const;

private:
	RandomLevelGenerator generator_;
};

#endif