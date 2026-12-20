#ifndef GAME_GAME_STATE_H_
#define GAME_GAME_STATE_H_

//чего игра ждёт от игрока.
enum class GameState {
	kChoosingStartingAbility,  //выбор стартовой способности
	kPlaying, //обычный ход игрока
	kChoosingUpgrade, //выбор новой способности или улучшения после повышения ранга
	kVictory,  //все уровни пройдены
	kDefeat  //робот игрока уничтожен
};

#endif