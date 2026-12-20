#include "overload.h"

Overload::Overload() : consumed_(false) {}

StatusId Overload::Id() const {
	return StatusId::kOverload;
}

std::string Overload::Name() const {
	return "Перегрузка";
}


bool Overload::BlocksAbility() const {
	return !consumed_;
}

void Overload::ConsumeAbilityBlock() {
	consumed_ = true;
}

bool Overload::IsExpired() const {
	return consumed_;
}

//несколько перегрузок срабатывают как одна поэтому объединять нечего
void Overload::Combine(const Status&) {}

std::unique_ptr<Status> Overload::Clone() const {
	return std::make_unique<Overload>();
}