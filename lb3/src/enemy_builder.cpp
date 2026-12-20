#include "enemy_builder.h"
#include "heal.h"
#include "teleport.h"

#include <cstdlib>
#include <memory>

EnemyBuilder::EnemyBuilder(int rank_bonus) : rank_bonus_(rank_bonus) {}

Robot EnemyBuilder::Create(int base_rank) const {
	//здоровье, атака, энергия, скорость
	Robot enemy(60, 10, 30, 2);
	enemy.set_friendly(false);

	//чтобы поднять ранг
	int rank = base_rank + rank_bonus_;
	while (enemy.rank() < rank)
		enemy.AddExp(enemy.exp_to_next_rank());

	GiveRandomAbility(enemy);
	return enemy;
}


void EnemyBuilder::GiveRandomAbility(Robot& enemy) const {
	if (rand() % 2 == 0)
		enemy.AddAbility(std::make_unique<Heal>());
	else
		enemy.AddAbility(std::make_unique<Teleport>());
}