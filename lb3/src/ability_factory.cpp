#include "ability_factory.h"
#include "heal.h"
#include "hit_all_around.h"
#include "ranged_attack.h"
#include "robot.h"
#include "teleport.h"  

std::unique_ptr<Ability> AbilityFactory::Create(int ability_kind) const {
	switch (ability_kind) {
		case 0:
			return std::make_unique<HitAllAround>();
		case 1:
			return std::make_unique<RangedAttack>();
		case 2:
			return std::make_unique<Heal>();
		case 3:
			return std::make_unique<Teleport>();
		default:
			return nullptr;
	}
}

std::string AbilityFactory::NameOf(int ability_kind) const{
	std::unique_ptr<Ability> ability = Create(ability_kind);
	if (!ability) {  
		return "";
	}
	return ability->Name();
}

int AbilityFactory::KindOf(const Ability& ability) const {
	for (int kind = 0; kind < kAbilityCount; ++kind) {
		if (NameOf(kind) == ability.Name()) {
			return kind;
		}
	}
	return -1;
}

bool AbilityFactory::IsOwned(const Robot& robot, int ability_kind) const {
	for (int index = 0; index < robot.ability_count(); ++index) {
		if (KindOf(robot.ability_at(index)) == ability_kind) {
			return true;
		}
	}
	return false;
}