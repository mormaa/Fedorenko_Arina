#ifndef GAME_ENEMY_BUILDER_H_
#define GAME_ENEMY_BUILDER_H_

#include "robot.h"

class EnemyBuilder {
public:
	explicit EnemyBuilder(int rank_bonus);
	Robot Create(int base_rank) const;

private: 
	void GiveRandomAbility(Robot& enemy) const;

	int rank_bonus_;  
};

#endif