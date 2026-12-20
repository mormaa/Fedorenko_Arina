#ifndef GAME_ENERGY_POTION_H_
#define GAME_ENERGY_POTION_H_

#include "item.h"

class EnergyPotion : public Item{
public:
	explicit EnergyPotion(int amount);

	std::string Name() const override;
	void Use(Robot& user) const override;

	int amount() const;

private:
	int amount_;	
};

#endif