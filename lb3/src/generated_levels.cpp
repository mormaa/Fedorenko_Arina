#include "generated_levels.h"

#include <utility>

//все случайные уровни
GeneratedLevels::GeneratedLevels(int enemy_rank_bonus) : generator_(12, 12, enemy_rank_bonus) {}

Level GeneratedLevels::CreateLevel(int level_number,Robot player) const {
	return generator_.CreateLevel(level_number, std::move(player));
}