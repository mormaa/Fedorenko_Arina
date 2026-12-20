#include "game.h"

#include <utility> 

#include "fixed_levels.h"
#include "game_builder.h"
#include "infinite_levels.h"
#include "random_levels.h"

template <typename Strategy>
Game<Strategy>::Game(Strategy strategy, const Difficulty& difficulty)
		: strategy_(std::move(strategy)),
		difficulty_(difficulty),
		enemy_builder_(difficulty.EnemyRankBonus()),
		state_(GameState::kChoosingStartingAbility),
		level_number_(1),
		enemies_turn_pending_(false) {}

template <typename Strategy>
void Game<Strategy>::Start() {
	level_number_ = 1;
	level_ = strategy_.CreateLevel(level_number_, CreateHero());
	state_ = GameState::kChoosingStartingAbility;	
	enemies_turn_pending_ = false;
	player_turn_.StartNewTurn();
	events_.Add(GameEventType::kLevelStarted, true, level_number_);
}


template <typename Strategy>
bool Game<Strategy>::Restore(int level_number, int abilities_used, Level level) {
	if (!strategy_.HasLevel(level_number)) {
		return false;
	}
	level_number_ = level_number;
	level_ = std::move(level);
	state_ = GameState::kPlaying;
	enemies_turn_pending_ = false;
	player_turn_.set_abilities_used(abilities_used);
	events_.TakeAll();
	return true;
}


template <typename Strategy>
bool Game<Strategy>::Execute(const Command& command) {
	switch (state_) {
		case GameState::kChoosingStartingAbility:
			return ExecuteStartingChoice(command);
		case GameState::kChoosingUpgrade:
			return ExecuteRankUpChoice(command);
		case GameState::kPlaying:
			return ExecutePlayerAction(command);
		default:
			return false;
	}
}

template <typename Strategy>
std::vector<GameEvent> Game<Strategy>::TakeEvents() {
	return events_.TakeAll();
}
template <typename Strategy>
GameState Game<Strategy>::state() const {
	return state_;
}
template <typename Strategy>
bool Game<Strategy>::IsFinished() const {
	return state_ == GameState::kVictory || state_ == GameState::kDefeat;
}

template <typename Strategy>
const Level& Game<Strategy>::level() const {
	return level_ ;
}

template <typename Strategy>
int Game<Strategy>::level_number() const {
	return level_number_;
}


template <typename Strategy>
LevelMode Game<Strategy>::mode() const {
	return strategy_.mode();
}

template <typename Strategy>
const Difficulty& Game<Strategy>::difficulty() const {
	return difficulty_;
}

template <typename Strategy>
int Game<Strategy>::abilities_used_this_turn() const {
	return player_turn_.abilities_used();
}

template <typename Strategy>
std::vector<int> Game<Strategy>::LearnableAbilities() const {
	return ability_choices_.LearnableKinds(level_.player());
}

template <typename Strategy>
std::vector<int> Game<Strategy>::UpgradableAbilities() const {
	return ability_choices_.UpgradableIndices(level_.player(), difficulty_);
}

template <typename Strategy>
bool Game<Strategy>::ExecuteStartingChoice(const Command& command) {
	if (command.type() == CommandType::kLearnAbility && ability_choices_.Learn(level_.player(), command.index(), events_)) {
		state_ = GameState::kPlaying;
		return true;
	}
	return false;
}

template <typename Strategy>
bool Game<Strategy>::ExecuteRankUpChoice(const Command& command) {
	bool done = false;
	if (command.type() == CommandType::kLearnAbility)
		done = ability_choices_.Learn(level_.player(), command.index(), events_);
	else if (command.type() == CommandType::kUpgradeAbility)
		done = ability_choices_.Upgrade(level_.player(), command.index(), difficulty_, events_);
	if (done) {
		state_ = GameState::kPlaying;
		ContinueTurn();
	}
	return done;
}


template <typename Strategy>
bool Game<Strategy>::ExecutePlayerAction(const Command& command) {
	int rank_before = level_.player().rank();
	bool done = false;
	bool turn_ends = false;
	switch (command.type()) {
		case CommandType::kMove:
			done = player_turn_.Move(level_, command.dx(), command.dy(), events_);
			turn_ends = done;
			break;
		case CommandType::kUseAbility:
			done = player_turn_.UseAbility(level_, command.index(), command.target(),
					difficulty_, events_);
			break;	
		case CommandType::kUseItem:
			done = player_turn_.UseItem(level_, command.index(), events_);
			break;
		default:
			break;
	}
	if (!done) {
		return false;
	}
	enemies_turn_pending_ = turn_ends;
	if (level_.player().rank() > rank_before) {
		OnRankUp();
	}
	//пока игрок выбирает улучшение ход не продолжается
	if (state_ == GameState::kPlaying) {
		ContinueTurn();
	}
	return true;
}

template <typename Strategy>
void Game<Strategy>::OnRankUp() {
	events_.Add(GameEventType::kRankReached, true, level_.player().rank());
	if (ability_choices_.HasChoice(level_.player(), difficulty_)) {
		state_ = GameState::kChoosingUpgrade;
	} else {
		events_.Add(GameEventType::kNothingToChoose);
	}
}

template <typename Strategy>
void Game<Strategy>::ContinueTurn() {
	if (FinishLevelIfOver() || enemies_turn_pending_ == false)
		return;
	enemies_turn_pending_ = false;
	enemy_turn_.Run(level_, events_);
	turn_end_.Run(level_, difficulty_, events_);
	factory_spawner_.Run(level_, level_number_, enemy_builder_, events_);
	player_turn_.StartNewTurn();
	FinishLevelIfOver();
}

template <typename Strategy>
bool Game<Strategy>::FinishLevelIfOver() {
	if (level_.IsDefeat()) {
		state_ = GameState::kDefeat;
		return true;
	}
	if (!level_.IsVictory()) {
		return false;
	}
	events_.Add(GameEventType::kLevelCompleted, true, level_number_);
	if (strategy_.HasLevel(level_number_ + 1)) {
		StartNextLevel();
	} else {
		state_ = GameState::kVictory;
	}
	return true;
}

//игрок сохраняет ранг, способности, опыт и здоровье
//энергия восстанавливается, статусы снимаются
template <typename Strategy>
void Game<Strategy>::StartNextLevel() {
	Robot hero = std::move(level_.player());
	hero.RestoreEnergy();
	hero.ResetSpeed();
	if (!difficulty_.HasModifier(GameModifier::kStatusesKeptBetweenLevels)) {
		hero.ClearStatuses();
	}
	++level_number_;
	level_ = strategy_.CreateLevel(level_number_, std::move(hero));
	enemies_turn_pending_ = false;
	player_turn_.StartNewTurn();
	events_.Add(GameEventType::kLevelStarted, true, level_number_);
}

template <typename Strategy>
Robot Game<Strategy>::CreateHero() const {
	//здоровье, атака, энергия, скорость
	Robot hero(100, 15, 50, 3);
	hero.set_friendly(true);
	hero.GiveInventory();
	return hero;
}


//шаблон компилируется для трех стратегий уровней
template class Game<FixedLevels>;
template class Game<RandomLevels<GameBuilder::kRandomLevelCount>>;
template class Game<InfiniteLevels>;