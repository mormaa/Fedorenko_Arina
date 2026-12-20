#include "status_factory.h"

#include <cstdlib>

#include "burn.h"
#include "overload.h"
#include "shield.h"
#include "slow.h"

//случайный статус
std::unique_ptr<Status> StatusFactory::CreateRandom() const {
	int kind = std::rand() % 4;
	if (kind == 0)
		return std::make_unique<Slow>(1);
	if (kind == 1)
		return std::make_unique<Overload>() ;
	if (kind == 2)
		return std::make_unique<Burn>(2, 3); //2 хода по 3 урона
	return std::make_unique<Shield>(10);
}
