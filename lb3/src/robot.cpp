#include "robot.h"

#include <algorithm>
#include <cstdlib>
#include <utility>

namespace {
	constexpr int kFirstRankExp = 100;
	constexpr int kExpPerHit = 20;
	constexpr int kHealthPerRank = 20;
	constexpr int kAttackPerRank = 5;
	constexpr int kEnergyPerRank = 10;
}

Robot::Robot(int max_health, int attack, int max_energy, int speed)
		: health_(std::max(max_health, 1)),
		max_health_(std::max(max_health, 1)),
		attack_(std::max(attack, 0)),
		energy_(std::max(max_energy, 0)),
		max_energy_(std::max(max_energy, 0)),
		exp_(0),
		exp_to_next_rank_(kFirstRankExp),
		rank_(1),
		friendly_(true),
		speed_(std::max(speed, 1)),
		remaining_speed_(std::max(speed,  1)),
		x_(0),
		y_(0) {}

int Robot::health() const {
	return health_;
}

int Robot::max_health() const {
	return max_health_;
}

int Robot::attack() const {
	int value = attack_;
	for (const std::unique_ptr<Status>& status : statuses_) {
		value = status->ModifyAttack(value);
	}
	return value;
}

int Robot::base_attack() const {
	return attack_;
}
int Robot::energy() const {
	return energy_;
}

int Robot::max_energy() const {
	return max_energy_;
}

int Robot::exp() const {
	return exp_;
}

int Robot::exp_to_next_rank() const {
	return exp_to_next_rank_;
}

int Robot::rank() const {
	return rank_;
}


bool Robot::is_friendly() const {
	return friendly_;
}


bool Robot::is_alive() const {
	return health_ > 0;
}

int Robot::speed() const {
	return speed_;
}


int Robot::remaining_speed() const {
	return remaining_speed_;
}

int Robot::x() const {
	return x_;
}

int Robot::y() const {
	return y_;
}

void Robot::set_health(int value) {
	health_ = std::min(std::max(value, 0), max_health_);
}


void Robot::set_max_health(int value) {
	max_health_ = std::max(value, 1);
	health_ = std::min(health_, max_health_);
}
void Robot::set_energy(int value) {
	energy_ = std::min(std::max(value, 0), max_energy_);
}
void Robot::set_max_energy(int value) {
	max_energy_ = std::max(value, 0);
	energy_ = std::min(energy_, max_energy_);
}
void Robot::set_attack(int value) {
	attack_ =  std::max(value, 0);
}
void Robot::set_friendly(bool value) {
	friendly_ = value;
}
void Robot::set_exp(int value) {
	exp_ = 0;
	AddExp(value);
}

void Robot::RestoreProgress(int rank, int exp, int exp_to_next_rank) {
	rank_ = std::max(rank, 1);
	exp_to_next_rank_ = std::max(exp_to_next_rank, 1);
	exp_ = std::min(std::max(exp, 0), exp_to_next_rank_ - 1);
}

void Robot::Heal(int amount) {
	if (amount > 0) {
		set_health(health_ + amount);
	}
}


void Robot::TakeDamage(int amount) {
	if (amount < 0) {
		return;
	}
	int damage_left = amount;
	for (std::unique_ptr<Status>& status : statuses_) {
		damage_left = status->AbsorbDamage(damage_left);
		if (damage_left <= 0) {
			break;
		}
	}
	set_health(health_ - damage_left);
	RemoveExpiredStatuses();
}

void Robot::AddExp(int amount) {
	if (amount <= 0) {
		return;
	}
	exp_ += amount;
	while (exp_ >= exp_to_next_rank_) {
		exp_ -= exp_to_next_rank_;
		LevelUp();
	}
}

void Robot::LevelUp() {
	rank_ += 1;
	max_health_ += kHealthPerRank;
	attack_ += kAttackPerRank ;
	max_energy_ += kEnergyPerRank;
	health_ = max_health_;
	energy_ = max_energy_;
	exp_to_next_rank_ = exp_to_next_rank_ * 3 / 2;
}

bool Robot::Interact(Robot& other) {
	if (energy_ < kInteractCost) {
		return false;
	}
	set_energy(energy_ - kInteractCost);
	if (friendly_ == other.friendly_) {
		other.Heal(attack());
	} else {
		other.TakeDamage(attack());
		AddExp(kExpPerHit);
	}
	return true;
}
bool Robot::SetPosition(int x, int y, const GameField& field) {
	if (!field.IsPassable(x, y)) {
		return false;
	}
	x_ = x;
	y_ = y;
	return true;
}
int Robot::DistanceTo(int x, int y) const {
	return std::max(std::abs(x_ - x), std::abs(y_ - y));
}

//робот идет в выбранную сторону пока хватает скорости
//если на пути стоит другой робот происходит взаимодействие
bool Robot::Move(int dx, int dy, const GameField& field, std::vector<Robot>& robots) {
	if (IsMovementBlocked()) {
		return false;
	}
	bool moved = false;
	while (remaining_speed_ > 0) {
		int next_x = x_ + dx;
		int next_y = y_ + dy;
		if (!field.IsPassable(next_x, next_y)) {
			break;
		}
		int step_cost = field.CostXY(next_x, next_y);
		if (step_cost > remaining_speed_) {
			break;
		}
		for (Robot& other : robots) {
			if (&other != this && other.is_alive() && other.x() == next_x && other.y() == next_y) {
				Interact(other);
				return moved;
			}
		}
		x_ = next_x;
		y_ = next_y;
		remaining_speed_ -= step_cost;
		moved = true;
	}
	return moved;
}

bool Robot::IsMovementBlocked() const {
	for (const std::unique_ptr<Status>& status : statuses_) {
		if (status->BlocksMovement()) {
			return true;
		}
	}
	return false;
}


void Robot::ResetSpeed() {
	remaining_speed_ = speed_;
}

void Robot::AddAbility(std::unique_ptr<Ability> ability) {
	if (ability) {
		abilities_.push_back(std::move(ability));
	}
}

int Robot::ability_count() const {
	return static_cast<int>(abilities_.size());
}


const Ability& Robot::ability_at(int index) const {
	return *abilities_[index];
}


Ability& Robot::ability_at(int index) {
	return *abilities_[index]; 
}

bool Robot::UseAbility(int ability_index, const GameField& field,
		std::vector<Robot>& robots, const AbilityTarget& target) {
	if (ability_index < 0 || ability_index >= ability_count()) {
		return false;
	}
	const Ability& ability = *abilities_[ability_index];
	if (energy_ < ability.EnergyCost()) {
		return false;
	}
	if (!ability.CanUse(*this, field, robots, target)) {
		return false;
	}
	// Перегрузка срывает попытку и пропадает.
	for (std::unique_ptr<Status>& status : statuses_) {
		if (status->BlocksAbility()) { 
			status->ConsumeAbilityBlock();
			RemoveExpiredStatuses();
			return false;
		}
	}
	set_energy(energy_ - ability.EnergyCost());
	ability.Use(*this, field, robots, target);
	return true;
}

void Robot::ApplyStatus(std::unique_ptr<Status> status) {
	if (!status) {
		return;
	}
	status->OnApply(*this);
	if (status->IsExpired()) {
		return;
	}
	for (std::unique_ptr<Status>& existing : statuses_) {
		if (existing->MergeWith(*status)) {
			return;
		}
	}
	statuses_.push_back(std::move(status));
}

int Robot::status_count() const {
	return static_cast<int>(statuses_.size());
}


const Status& Robot::status_at(int index) const {
	return *statuses_[index];
}
void Robot::ClearStatuses() {
	statuses_.clear();
}


void Robot::RemoveExpiredStatuses() {
	for (int index = status_count() - 1; index >= 0; --index) {
		if (statuses_[index]->IsExpired()) {
			statuses_.erase(statuses_.begin() + index);
		}	
	}
}

void Robot::OnTurnEnd() {
	int damage = 0;
	for (std::unique_ptr<Status>& status : statuses_) {
		damage += status->OnTurnEnd();
	}
	if (damage > 0) {
		TakeDamage(damage);
	}
	RemoveExpiredStatuses();
}

void Robot::GiveInventory() {
	if (!inventory_) {
		inventory_ = std::make_unique<Inventory>();
	}
}


Inventory* Robot::inventory() {
	return inventory_.get();
}

const Inventory* Robot::inventory() const {
	return inventory_.get();
}

void Robot::RestoreEnergy() {
	energy_ = max_energy_;
}