#include "shield.h"

#include <algorithm>

Shield::Shield(int amount) : amount_(std::max(amount, 0)) {}

StatusId Shield::Id() const {
	return StatusId::kShield;
} 

std::string Shield::Name() const {
	return "Щит";
}


int Shield::AbsorbDamage(int damage){
	if (damage <= 0) {
		return damage;
	}
	if (amount_ >= damage) {
		amount_ -= damage;
		return 0;
	}
	int damage_left = damage - amount_;
	amount_ = 0;
	return damage_left;
}

bool Shield::IsExpired() const {
	return amount_ <= 0;
}

int Shield::amount() const {
	return amount_;
}

//несколько щитов складываются
void Shield::Combine(const Status& other) {
	amount_ += static_cast<const Shield&>(other).amount_;
}

std::unique_ptr<Status> Shield::Clone() const {
	return std::make_unique<Shield>(amount_);
}