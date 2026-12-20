#ifndef GAME_DIFFICULTY_H_
#define GAME_DIFFICULTY_H_

#include <vector>

#include "difficulty_level.h"
#include "game_modifier.h"

//сила врагов и набор модификаторов
class Difficulty {
public:
	//легкая без модификаторов
	Difficulty();
	//модификаторы выбираются случайно
	explicit Difficulty(DifficultyLevel level);
	//модификаторы при загрузке сохранения
	Difficulty(DifficultyLevel level, const std::vector<bool>& modifiers);

	DifficultyLevel level() const;
	int EnemyRankBonus() const;
	bool HasModifier(GameModifier modifier) const;

private:
	void ChooseRandomModifiers(int count);

	DifficultyLevel level_;
	std::vector<bool> modifiers_;  //modifiers_[?] включен ли
};

#endif
