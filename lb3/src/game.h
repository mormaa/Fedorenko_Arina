#ifndef GAME_GAME_H_
#define GAME_GAME_H_

#include <vector>

#include "ability_choices.h"
#include "difficulty.h"
#include "enemy_builder.h"
#include "enemy_turn.h"
#include "event_log.h"
#include "factory_spawner.h"
#include "igame.h"
#include "level.h"
#include "player_turn.h"
#include "turn_end.h"

//Strategy класс, который создаёт уровни и знает их количество
template <typename Strategy>
class Game : public IGame {
public:
	Game(Strategy strategy, const Difficulty& difficulty);

	void Start() override;
	bool Restore(int level_number, int abilities_used, Level level) override;
	bool Execute(const Command& command) override;
	std::vector<GameEvent> TakeEvents() override;

	GameState state() const override;
	bool IsFinished() const override;
	const Level& level() const override;
	int level_number() const override;
	LevelMode mode() const override;
	const Difficulty& difficulty() const override;
	int abilities_used_this_turn() const override;
	std::vector<int> LearnableAbilities() const override;
	std::vector<int> UpgradableAbilities() const override;

private:
	bool ExecuteStartingChoice(const Command& command);
	bool ExecuteRankUpChoice(const Command& command);
	bool ExecutePlayerAction(const Command& command);

	void OnRankUp();
	//завершает ход: если игрок сделал шаг ходят враги и наступает конец хода
	void ContinueTurn();
	//проверяет победу и поражение на уровне. true- уровень закончился
	bool FinishLevelIfOver();
	void StartNextLevel();
	Robot CreateHero() const;

	Strategy strategy_;
	Difficulty difficulty_;
	EnemyBuilder enemy_builder_;
	Level level_;
	GameState state_;
	int level_number_;
	bool enemies_turn_pending_;  //игрок сделал шаг, но враги ещё не ходили

	EventLog events_;
	PlayerTurn player_turn_;
	EnemyTurn enemy_turn_;
	TurnEnd turn_end_;
	FactorySpawner factory_spawner_;
	AbilityChoices ability_choices_;
};

#endif