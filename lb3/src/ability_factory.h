#ifndef GAME_ABILITY_FACTORY_H_
#define GAME_ABILITY_FACTORY_H_

#include <memory>
#include <string>

#include "ability.h"

class Robot ;

//создаeт способности по их виду
class AbilityFactory {
public:
	static constexpr int kAbilityCount = 4;

	std::unique_ptr<Ability> Create(int ability_kind) const;
	std::string NameOf(int ability_kind) const;

	//уже существующая способность или неизвестная
	int KindOf(const Ability& ability) const;

	//есть ли уже способность
	bool IsOwned(const Robot& robot, int ability_kind) const;
};

#endif