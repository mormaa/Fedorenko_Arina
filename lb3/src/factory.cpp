#include "factory.h"

#include <algorithm>

Factory::Factory(int x, int y, int period, int turns_since_spawn)
		: x_(x),
		y_(y),
		period_(std::max(period, 1)),
		turns_since_spawn_(std::max(turns_since_spawn, 0)) {}

int Factory::x() const {
	return x_;
}


int Factory::y() const {  
	return y_;
}

int Factory::period() const {
	return period_;
}

int Factory::turns_since_spawn() const {
	return turns_since_spawn_;
}

bool Factory::Occupies(int cell_x, int cell_y) const {
	return cell_x >= x_ && cell_x < x_ + kSize && cell_y >= y_ && cell_y < y_ + kSize;
}

void Factory::EndTurn() {
	++turns_since_spawn_;
}

bool Factory::ReadyToSpawn() const {
	return turns_since_spawn_ >= period_;
}

void Factory::OnSpawned() {
	turns_since_spawn_ = 0;
}