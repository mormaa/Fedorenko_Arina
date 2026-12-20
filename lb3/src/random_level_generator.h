#ifndef GAME_RANDOM_LEVEL_GENERATOR_H_
#define GAME_RANDOM_LEVEL_GENERATOR_H_

#include <memory>

#include "enemy_builder.h"
#include "item.h"
#include "level.h"
#include "robot.h"
#include "status_factory.h"

//создает случайные уровни
class RandomLevelGenerator {
public:
	RandomLevelGenerator(int width, int height, int enemy_rank_bonus);

	Level CreateLevel(int level_number, Robot player) const;

private:
	void BuildTerrain(Level& level) const;
	void RemoveUnreachableCells(Level& level) const;
	void PlaceFactory(Level& level, int level_number) const;
	void PlaceEnemies(Level& level, int level_number) const;
	void PlaceCellStatuses(Level& level, int level_number) const;
	void AddRandomCellStatus(Cell& cell) const;

	bool FindFreeCell(const Level& level, int min_distance, int& x, int& y) const;
	std::shared_ptr<const Item> CreateRandomItem() const;

	int width_;
	int height_;
	EnemyBuilder enemy_builder_;
	StatusFactory status_factory_;
};

#endif