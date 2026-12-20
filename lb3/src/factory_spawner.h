#ifndef GAME_FACTORY_SPAWNER_H_
#define GAME_FACTORY_SPAWNER_H_

#include "enemy_builder.h"
#include "event_log.h"
#include "factory.h"
#include "level.h"

class FactorySpawner {
public:
	void Run(Level& level, int level_number, const EnemyBuilder& enemy_builder,
			EventLog& events) const;

private: 
	bool SpawnNear(Level& level, const Factory& factory, int level_number,
			const EnemyBuilder& enemy_builder) const;
};

#endif