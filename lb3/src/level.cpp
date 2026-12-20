#include "level.h"

Level::Level() : field_(GameField::kMinSize, GameField::kMinSize) {}

Level::Level(int width, int height) : field_(width, height) {}

GameField& Level::field() {
	return field_;
}

const GameField& Level::field() const {
	return field_;
}

std::vector<Robot>& Level::robots() {
	return robots_;
}

const std::vector<Robot>& Level::robots() const {
	return robots_;
}


std::vector<Factory>& Level::factories() {
	return factories_;
}


const std::vector<Factory>& Level::factories() const {
	return factories_;
}

int Level::player_index() const {
	return kPlayerIndex;
}

Robot& Level::player() {
	return robots_[kPlayerIndex];
}

const Robot& Level::player() const {
	return robots_[kPlayerIndex];
}
bool Level::IsCellOccupied(int x, int y) const {
	for (const Robot& robot : robots_) {
		if (robot.is_alive() && robot.x() == x && robot.y() == y) {
			return true;
		}
	}
	return false;
}

//игрок под номером 0, его не проверяем
bool Level::IsVictory() const {
	for (int i = 1; i < (int)robots_.size(); i++)
		if (robots_[i].is_alive())
			return false;
	return true;
}

bool Level::IsDefeat() const {
	return !robots_[kPlayerIndex].is_alive(); 
}