#ifndef GAME_STATUS_FACTORY_H_
#define GAME_STATUS_FACTORY_H_

#include <memory>

#include "status.h"

//создаёт случайный статус
class StatusFactory {
public:
	std::unique_ptr<Status> CreateRandom() const;
};	

#endif