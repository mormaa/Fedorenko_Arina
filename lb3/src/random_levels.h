#ifndef GAME_RANDOM_LEVELS_H_  
#define GAME_RANDOM_LEVELS_H_

#include "generated_levels.h"
#include "level_mode.h"

//стратегия случайные уровни
template <int kLevelCount>
class RandomLevels : public GeneratedLevels {
public:
	explicit RandomLevels(int enemy_rank_bonus) : GeneratedLevels(enemy_rank_bonus) {}

	bool HasLevel(int level_number) const {
		return level_number >= 1 && level_number <= kLevelCount;
	}

	LevelMode mode() const {
		return LevelMode::kRandom;
	}
};

#endif