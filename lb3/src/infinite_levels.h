#ifndef GAME_INFINITE_LEVELS_H_
#define GAME_INFINITE_LEVELS_H_

#include "generated_levels.h"	
#include "level_mode.h"

//бесконечный режим
class InfiniteLevels : public GeneratedLevels {
public:
	explicit InfiniteLevels(int enemy_rank_bonus) : GeneratedLevels(enemy_rank_bonus) {}

	bool HasLevel(int level_number) const {
		return level_number >= 1;
	}

	LevelMode mode() const {
		return LevelMode::kInfinite ;
	}
};

#endif