#include "cell.h"
#include "robot.h"

#include <cstdlib>
#include <utility>

Cell::Cell() : cost_(1) {}

Cell::Cell(int cost) : cost_(cost < 0 ? 1 : cost) {}

bool Cell::is_passable() const {
	return cost_ > 0;
}
int Cell::cost() const {
	return cost_;
}
void Cell::set_wall() {
	cost_ = 0;
}

void Cell::set_cost(int cost) {
	if (cost >= 1) {
		cost_ = cost;
	}
}

void Cell::AddStatus(std::unique_ptr<Status> status) {
	if (status) {
		statuses_.push_back(std::move(status));
	}
}

int Cell::status_count() const {
	return static_cast<int>(statuses_.size());
}

const Status* Cell::status_at(int index) const {
	if (index < 0 || index >= status_count()) {
		return nullptr;
	}
	return statuses_[index].get() ;
}


void Cell::ApplyStatusesTo(Robot& robot) const {
	for (const std::unique_ptr<Status>& status : statuses_) {
		robot.ApplyStatus(status->Clone());
	}
}


void Cell::RemoveRandomStatus() {
	if (statuses_.empty()) {
		return; 
	}
	int index = std::rand() % status_count();
	statuses_.erase(statuses_.begin() + index);
}