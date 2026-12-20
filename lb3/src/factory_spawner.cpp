#include "factory_spawner.h"

#include <utility>

void FactorySpawner::Run(Level& level, int level_number, const EnemyBuilder& enemy_builder,
		EventLog& events) const {
	for (Factory& factory : level.factories()) {
		factory.EndTurn();
		if (factory.ReadyToSpawn() && SpawnNear(level, factory, level_number, enemy_builder)) {
			factory.OnSpawned();
			events.Add(GameEventType::kEnemySpawned);
		}
	}
}

//ищет свободную клетку в кольце вокруг завода
bool FactorySpawner::SpawnNear(Level& level, const Factory& factory, int level_number,
		const EnemyBuilder& enemy_builder) const {
	for (int y = factory.y() - 1; y <= factory.y() + Factory::kSize; ++y) {
		for (int x = factory.x() - 1; x <= factory.x() + Factory::kSize; ++x) {
			if (!level.field().IsPassable(x, y) || level.IsCellOccupied(x, y)) {
				continue;
			}
			Robot enemy = enemy_builder.Create(level_number);
			enemy.SetPosition(x, y, level.field());
			level.robots().push_back(std::move(enemy));
			return true;
		}
	}
	return false;
}
