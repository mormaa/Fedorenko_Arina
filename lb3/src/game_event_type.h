#ifndef GAME_GAME_EVENT_TYPE_H_
#define GAME_GAME_EVENT_TYPE_H_

//что произошло в игре
enum class GameEventType {
	kLevelStarted, //номер уровня
	kLevelCompleted,    
	kEnemiesTurnStarted,	
	kEnemySpawned,
	kMovementBlocked, //by_player
	kDamageDealt, //by_player, amount- урон
	kHealed,  //by_player, amount- сколько здоровья восстановлено
	kCellStatusesApplied,  //by_player, amount- сколько статусов наложила клетка
	kNotEnoughEnergy, //сколько энергии нужно
	kAbilityFailed,
	kAbilityLimitReached,
	kRankReached, //новый ранг
	kAbilityLearned, //название способности
	kAbilityUpgraded,
	kNothingToChoose,
	kItemUsed,  
	kRandomStatusApplied  
};

#endif