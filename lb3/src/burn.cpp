#include "burn.h"

#include <algorithm>

Burn::Burn(int duration, int damage)
		: turns_left_(std::max(duration, 1)), damage_(std::max(damage, 0)) {}

StatusId Burn::Id() const {
	return StatusId::kBurn;
}

std::string Burn::Name() const {
	return "Горение";
}
int Burn::OnTurnEnd() {
	if (turns_left_ <= 0) {
		return 0;
	}
	--turns_left_;
	return damage_;
}

bool Burn::IsExpired() const {
	return turns_left_ <= 0;
}

int Burn::turns_left() const {
	return turns_left_;
}

int Burn::damage() const {
	return damage_;
}

void Burn::Combine(const Status& other) {
	const Burn& other_burn = static_cast<const Burn&>(other);
	turns_left_ += other_burn.turns_left_;
	damage_ = std::max(damage_, other_burn.damage_) ;
}

std::unique_ptr<Status> Burn::Clone() const {
	return std::make_unique<Burn>(turns_left_, damage_);
}
