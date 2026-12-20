#ifndef GAME_LEVEL_H_
#define GAME_LEVEL_H_

#include <vector>

#include "factory.h"
#include "gamefield.h"
#include "robot.h"

class Level {
public:
	static const int kPlayerIndex = 0;

	Level();
	Level(int width, int height);

	GameField& field();
	const GameField& field() const;

	std::vector<Robot>& robots();
	const std::vector<Robot>& robots() const;

	std::vector<Factory>& factories();
	const std::vector<Factory>& factories() const;

	int player_index() const;
	Robot& player();
	const Robot& player() const;

	bool IsCellOccupied(int x, int y) const;
	bool IsVictory() const;
	bool IsDefeat() const;

private:
	GameField field_;
	std::vector<Robot> robots_;
	std::vector<Factory> factories_;
};  

#endif