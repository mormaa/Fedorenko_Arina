#ifndef GAME_STATUS_ID_H_  
#define GAME_STATUS_ID_H_

//вид статуса. статусы одного вида объединяются в один
enum class StatusId {
	kSlow,
	kOverload,
	kBurn,
	kShield,
	kAttackBoost,
	kItemPickup
};

#endif