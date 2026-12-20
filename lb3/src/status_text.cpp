#include "status_text.h"

#include "attack_boost.h"
#include "burn.h"
#include "item_pickup.h"
#include "overload.h"
#include "shield.h"
#include "slow.h"

std::string StatusText::Write(const Status& status) const {
	switch (status.Id()) {
		case StatusId::kSlow:
			return "slow " + std::to_string(dynamic_cast<const Slow&>(status).turns_left());
		case StatusId::kOverload:
			return "overload";
		case StatusId::kBurn: {
			const Burn& burn = dynamic_cast<const Burn&>(status);
			return "burn " + std::to_string(burn.turns_left()) + " " + std::to_string(burn.damage());
		}
		case StatusId::kShield:
			return "shield " + std::to_string(dynamic_cast<const Shield&>(status).amount());
		case StatusId::kAttackBoost: {
			const AttackBoost& boost = dynamic_cast<const AttackBoost&>(status);
			return "attack_boost " + std::to_string(boost.bonus()) + " " + std::to_string(boost.turns_left());
		}
		case StatusId::kItemPickup:
			return "item " + item_text_.Write(dynamic_cast<const ItemPickup&>(status).item());
	}
	return "";
}

std::unique_ptr<Status> StatusText::Read(std::istringstream& values) const {
	std::string kind;
	values >> kind;
	int a = 0, b = 0; //параметры статуса, у разных статусов их разное количество

	if (kind == "slow" && values >> a)
		return std::make_unique<Slow>(a);
	if (kind == "overload")
		return std::make_unique<Overload>();
	if (kind == "burn" && values >> a >> b)
		return std::make_unique<Burn>(a, b);
	if (kind == "shield" && values >> a)
		return std::make_unique<Shield>(a);
	if (kind == "attack_boost" && values >> a >> b)
		return std::make_unique<AttackBoost>(a, b);
	if (kind == "item") {
		std::shared_ptr<const Item> item = item_text_.Read(values);
		if (item)
			return std::make_unique<ItemPickup>(item);
	}
	return nullptr;
}
