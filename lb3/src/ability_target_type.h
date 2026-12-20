#ifndef GAME_ABILITY_TARGET_TYPE_H_
#define GAME_ABILITY_TARGET_TYPE_H_

//какая цель нужна способности
enum class AbilityTargetType { 
	kNone, //удар вокруг, лечение
	kRobot, //дальний удар
	kCell //телепортация
};

#endif