#ifndef GAME_COMMAND_TYPE_H_
#define GAME_COMMAND_TYPE_H_

enum class CommandType {
	kMove,  //идти в сторону
	kUseAbility, 
	kUseItem, 
	kLearnAbility,
	kUpgradeAbility   
};

#endif
