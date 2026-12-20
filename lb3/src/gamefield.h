#ifndef GAME_GAMEFIELD_H_
#define GAME_GAMEFIELD_H_

#include <vector>	

#include "cell.h"

class GameField {
public:
	static constexpr int kMinSize = 4;
	static constexpr int kMaxSize = 15 ;

	GameField(int width, int height);

	int width() const;
	int height() const;

	bool InField(int x, int y) const;
	bool IsPassable(int x, int y) const;
	int CostXY(int x, int y) const;

	void SetCost(int x, int y, int cost);
	void SetWall(int x, int y);
	void SetFree(int x, int y);

	Cell& CellAt(int x, int y);
	const Cell& CellAt(int x, int y) const;

private:
	int width_;
	int height_;
	std::vector<std::vector<Cell>> cells_;
};

#endif