#include "slow.h"

#include <algorithm>

Slow::Slow(int turns) : turns_left_(std::max(turns, 1)), skip_next_turn_end_(true) {}

StatusId Slow::Id() const {
	return StatusId::kSlow;
}

std::string Slow::Name() const {
	return "Замедление";
}


int Slow::OnTurnEnd(){
	if (skip_next_turn_end_) {
		skip_next_turn_end_ = false;
		return 0;
	}
	if (turns_left_ > 0) {
		--turns_left_;
	}
	return 0;
}

bool Slow::BlocksMovement() const {
	return turns_left_ > 0;
}

bool Slow::IsExpired() const {
	return turns_left_ <= 0;
}

int Slow::turns_left() const {
	return turns_left_;
}

//несколько замедлений длятся несколько ходов
void Slow::Combine(const Status& other) {
	turns_left_ += static_cast<const Slow&>(other).turns_left_;
}

std::unique_ptr<Status> Slow::Clone() const {
	return std::make_unique<Slow>(turns_left_);
}