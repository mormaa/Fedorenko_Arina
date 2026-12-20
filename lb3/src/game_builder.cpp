#include "game_builder.h"
#include "fixed_levels.h"
#include "game.h"
#include "infinite_levels.h"
#include "random_levels.h"

#include <utility>  

GameBuilder::GameBuilder(const std::string& levels_file_path)
		: levels_file_path_(levels_file_path) {}

std::unique_ptr<IGame> GameBuilder::Create(LevelMode mode, const Difficulty& difficulty) const {
	int rank_bonus = difficulty.EnemyRankBonus();
	if (mode == LevelMode::kRandom) {
		RandomLevels<kRandomLevelCount> levels(rank_bonus);
		return std::make_unique<Game<RandomLevels<kRandomLevelCount>>>(levels, difficulty);
	}
	if (mode == LevelMode::kInfinite) {
		InfiniteLevels levels(rank_bonus);
		return std::make_unique<Game<InfiniteLevels>>(levels, difficulty);
	}
	FixedLevels levels(levels_file_path_, rank_bonus);
	if (!levels.IsValid()) {
		return nullptr ;
	}
	return std::make_unique<Game<FixedLevels>>(std::move(levels), difficulty);
}