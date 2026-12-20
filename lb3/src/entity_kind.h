#ifndef GAME_ENTITY_KIND_H_
#define GAME_ENTITY_KIND_H_

//что изображено в клетке поля
enum class EntityKind {
	kPlayer,
	kAlly,
	kEnemy,
	kFactory,
	kWall,
	kFloor,
	kSlowFloor, 
	kVerySlowFloor, 
	kStatusCell,  
	kCount //количество видов
};

#endif
