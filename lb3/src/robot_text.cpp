#include "robot_text.h"

#include <memory>
#include <sstream>
#include <utility>

using namespace std;

void RobotText::Write(ostream& output, const Robot& robot) const {
	output << "robot " << robot.x() << " " << robot.y() << "\n";
	output << "health " << robot.health() << " " << robot.max_health() << "\n";
	output << "attack " << robot.base_attack() << "\n";
	output << "energy " << robot.energy() << " " << robot.max_energy() << "\n";
	output << "progress " << robot.rank() << " " << robot.exp() << " " << robot.exp_to_next_rank() << "\n";
	output << "speed " << robot.speed() << "\n";
	output << "friendly " << robot.is_friendly() << "\n";
	WriteAbilities(output, robot);
	WriteStatuses(output, robot);
	WriteItems(output, robot);
}


void RobotText::WriteAbilities(ostream& output, const Robot& robot) const {
	output << "abilities " << robot.ability_count() << "\n";
	for (int i = 0; i < robot.ability_count(); i++) {
		const Ability& ability = robot.ability_at(i);
		output << "ability " << ability_factory_.KindOf(ability) << " " << ability.UpgradeLevel() << "\n";
	}
}

void RobotText::WriteStatuses(ostream& output, const Robot& robot) const {
	output << "statuses " << robot.status_count() << "\n";
	for (int i = 0; i < robot.status_count(); i++)
		output << "status " << status_text_.Write(robot.status_at(i)) << "\n";
}

void RobotText::WriteItems(ostream& output, const Robot& robot) const {
	// инвентарь есть только у игрока
	if (robot.inventory() == nullptr) {
		output << "items 0\n";
		return;
	}
	const Inventory& inventory = *robot.inventory();
	output << "items " << inventory.count() << "\n";
	for (int i = 0; i < inventory.count(); i++)
		output << "item " << item_text_.Write(inventory.item_at(i)) << "\n";
}

bool RobotText::Read(TextLineReader& reader, Level& level, bool is_player) const {
	istringstream line;
	int x, y;
	int health, max_health;
	int attack ;
	int energy, max_energy;
	int rank, exp, exp_to_next_rank;
	int speed;
	int friendly;

	bool ok = reader.ReadKeyLine("robot", line) && (line >> x >> y);
	ok = ok && reader.ReadKeyLine("health", line) && (line >> health >> max_health);
	ok = ok && reader.ReadKeyLine("attack", line) && (line >> attack);
	ok = ok && reader.ReadKeyLine("energy", line) && (line >> energy >> max_energy);
	ok = ok && reader.ReadKeyLine("progress", line) && (line >> rank >> exp >> exp_to_next_rank);
	ok = ok && reader.ReadKeyLine("speed", line) && (line >> speed);
	ok = ok && reader.ReadKeyLine("friendly", line) && (line >> friendly);
	if (!ok)
		return false;

	// робот должен стоять на свободной клетке, а значения быть в своих пределах
	if (!level.field().IsPassable(x, y) || level.IsCellOccupied(x, y))
		return false;
	if (health <= 0 || health > max_health || energy < 0 || energy > max_energy)
		return false;
	if (rank < 1 || exp >= exp_to_next_rank)
		return false;

	Robot robot(max_health, attack, max_energy, speed);	
	robot.set_health(health);
	robot.set_energy(energy);
	robot.RestoreProgress(rank, exp, exp_to_next_rank);
	robot.set_friendly(friendly != 0);
	robot.SetPosition(x, y, level.field());
	if (is_player)
		robot.GiveInventory();

	if (!ReadAbilities(reader, robot) || !ReadStatuses(reader, robot) || !ReadItems(reader, robot))
		return false;
	level.robots().push_back(move(robot));
	return true;
}

bool RobotText::ReadAbilities(TextLineReader& reader, Robot& robot) const {
	istringstream line;
	int count = 0;
	if (!reader.ReadKeyLine("abilities", line) || !(line >> count))
		return false;
	for (int i = 0; i < count; i++) {	
		int kind, upgrade_level;
		if (!reader.ReadKeyLine("ability", line) || !(line >> kind >> upgrade_level))
			return false;
		// одинаковых способностей у робота быть не может
		if (kind < 0 || kind >= AbilityFactory::kAbilityCount || ability_factory_.IsOwned(robot, kind))
			return false;
		unique_ptr<Ability> ability = ability_factory_.Create(kind);
		for (int j = 0; j < upgrade_level; j++)
			ability->Upgrade();
		robot.AddAbility(move(ability));
	}
	return true;
}
bool RobotText::ReadStatuses(TextLineReader& reader, Robot& robot) const {
	istringstream line;
	int count = 0; 
	if (!reader.ReadKeyLine("statuses", line) || !(line >> count))
		return false;
	for (int i = 0; i < count; i++) {
		if (!reader.ReadKeyLine("status", line))
			return false;
		unique_ptr<Status> status = status_text_.Read(line); 
		if (status == nullptr)
			return false;
		robot.ApplyStatus(move(status));
	}
	return true;
}

bool RobotText::ReadItems(TextLineReader& reader, Robot& robot) const {
	istringstream line;
	int count = 0;
	if (!reader.ReadKeyLine("items", line) || !(line >> count))
		return false;
	if (count == 0)
		return true;
	if (robot.inventory() == nullptr) // предметы бывают только у игрока
		return false;
	for (int i = 0; i < count; i++) {
		if (!reader.ReadKeyLine("item", line))
			return false;
		shared_ptr<const Item> item = item_text_.Read(line);
		if (!item)
			return false;
		robot.inventory()->Add(item);
	}
	return true;
}
