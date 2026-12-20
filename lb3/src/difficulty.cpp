#include "difficulty.h"

#include <cstdlib>

Difficulty::Difficulty() : level_(DifficultyLevel::kEasy), modifiers_(4, false) {}

Difficulty::Difficulty(DifficultyLevel level) : level_(level), modifiers_(4, false) {
	//легкая: 0 модификаторов, средняя 1, сложная 2
	ChooseRandomModifiers((int)level);
}

Difficulty::Difficulty(DifficultyLevel level, const std::vector<bool>& modifiers)
		: level_(level), modifiers_(modifiers) {}

DifficultyLevel Difficulty::level() const {
	return level_;
}

// легкая: враги обычные, средняя на 1 ранг выше, сложная на 2
int Difficulty::EnemyRankBonus() const {
	return (int)level_;
}

bool Difficulty::HasModifier(GameModifier modifier) const {
	return modifiers_[(int)modifier];	
}

void Difficulty::ChooseRandomModifiers(int count) {
	int chosen = 0;
	while (chosen < count) {
		int i = rand() % modifiers_.size();
		if (!modifiers_[i]) {
			modifiers_[i] = true;
			chosen++;
		}
	}
}