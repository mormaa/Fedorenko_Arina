#ifndef GAME_GAME_ACTION_H_
#define GAME_GAME_ACTION_H_

//действие игрока на которое назначается клавиша
enum class GameAction {
	kMoveUp,
	kMoveDown,
	kMoveLeft,
	kMoveRight,
	kAbility1,
	kAbility2,
	kAbility3,
	kAbility4,
	kUseItem,
	kSwitchView,
	kSave,
	kLoad,
	kQuitToMenu,
	kCount  //количество действий
};

#endif