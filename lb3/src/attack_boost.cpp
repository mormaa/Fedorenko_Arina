#include "attack_boost.h"

#include <algorithm>

AttackBoost::AttackBoost(int bonus, int turns)
		: bonus_(std::max(bonus, 0)), turns_left_(std::max(turns, 1)) {}

StatusId AttackBoost::Id() const {
	return StatusId::kAttackBoost;
}


std::string AttackBoost::Name() const {
	return "Усиление атаки";
}

int AttackBoost::OnTurnEnd() {
	if (turns_left_ > 0) {
		--turns_left_;
	}
	return 0;
}


int AttackBoost::ModifyAttack(int attack) const {
	return attack + bonus_;
}


bool AttackBoost::IsExpired() const {
	return turns_left_ <= 0 ;
}
int AttackBoost::bonus() const {
	return bonus_;
}


int AttackBoost::turns_left() const {
	return turns_left_;
}

void AttackBoost::Combine(const Status& other) {
	const AttackBoost& other_boost = static_cast<const AttackBoost&>(other);
	turns_left_ += other_boost.turns_left_;
	bonus_ = std::max(bonus_, other_boost.bonus_);
}

std::unique_ptr<Status> AttackBoost::Clone() const {
	return std::make_unique<AttackBoost>(bonus_, turns_left_);
}