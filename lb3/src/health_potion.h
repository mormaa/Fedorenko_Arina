#ifndef GAME_HEALTH_POTION_H_
#define GAME_HEALTH_POTION_H_

#include "item.h"

class HealthPotion : public Item {
public:
	explicit HealthPotion(int amount);

	std::string Name() const override;
	void Use(Robot& user) const override;

	int amount() const;

private:	
	int amount_;
};

#endif