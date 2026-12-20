#include "gamefield.h"

#include <algorithm>

//слишком маленький или слишком большой размер заменяется ближайшим допустимым
GameField::GameField(int width, int height)
		: width_(std::clamp(width, kMinSize, kMaxSize)),
		height_(std::clamp(height, kMinSize, kMaxSize)) {
	cells_.resize(height_);
	for (int y = 0; y < height_; ++y) {
		cells_[y].resize(width_);
	}
}

int GameField::width() const{
	return width_;
}
int GameField::height() const {
	return height_; 
}

bool GameField::InField(int x, int y) const {
	return x >= 0 && x < width_ && y >= 0 && y < height_;
}

bool GameField::IsPassable(int x, int y) const {
	if (!InField(x, y)) {
		return false;
	}
	return cells_[y][x].is_passable();
}


int GameField::CostXY(int x, int y) const{
	if (!InField(x, y)) {
		return 0;
	}
	return cells_[y][x].cost();
}

void GameField::SetCost(int x, int y, int cost) {
	if (InField(x, y)) {
		cells_[y][x].set_cost(cost);
	}
}

void GameField::SetWall(int x, int y) {
	if (InField(x, y)) {
		cells_[y][x].set_wall();
	}
}

void GameField::SetFree(int x, int y) {
	SetCost(x, y, 1);
}

Cell& GameField::CellAt(int x, int y) {
	return cells_[y][x];
}

const Cell& GameField::CellAt(int x, int y) const {
	return cells_[y][x];
}