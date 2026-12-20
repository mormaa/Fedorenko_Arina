#ifndef GAME_ATTACK_POTION_H_
#define GAME_ATTACK_POTION_H_

#include "item.h"

//зелье силы временно повышает атаку
class AttackPotion : public Item {
public:
	AttackPotion(int bonus, int turns);

	std::string Name() const override;
	void Use(Robot& user) const override;

	int bonus() const;
	int turns() const;
private:
	int bonus_;
	int turns_;  
} ;

#endif