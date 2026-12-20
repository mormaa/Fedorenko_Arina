#ifndef GAME_CELL_H_
#define GAME_CELL_H_

#include <memory>
#include <vector>

#include "status.h"

class Robot;

//0 стена, 1 и больше сколько скорости
class Cell {
public:
	Cell();
	explicit Cell(int cost);

	bool is_passable() const;
	int cost() const ;

	void set_wall();
	void set_cost(int cost);

	void AddStatus(std::unique_ptr<Status> status);
	int status_count() const;
	const Status* status_at(int index) const;

	void ApplyStatusesTo(Robot& robot) const;
	void RemoveRandomStatus();

private:
	int cost_;
	std::vector<std::unique_ptr<Status>> statuses_;
};

#endif