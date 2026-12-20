#include "command_reader.h"

CommandReader::CommandReader(const IRenderer& renderer, ConsoleInput& input)  
		: renderer_(renderer), input_(input), choice_reader_(renderer, input) {}

bool CommandReader::ReadStartingAbility(Command& command){
	std::vector<int> kinds;
	for (int i = 0; i < AbilityFactory::kAbilityCount; i++)
		kinds.push_back(i);
	renderer_.ShowStartingAbilityChoice(AbilityNames(kinds));
	int choice = choice_reader_.Read(AbilityFactory::kAbilityCount);
	if (choice <= 0)
		return false;
	//номер в меню на 1 больше номера способности
	command = Command(CommandType::kLearnAbility, choice - 1);
	return true;
}

//номера 1..L новые способности, L+1..L+U улучшения
bool CommandReader::ReadRankUpChoice(const IGame& game, Command& command){
	std::vector<int> learnable_kinds = game.LearnableAbilities();
	std::vector<int> upgradable_indices = game.UpgradableAbilities();
	renderer_.ShowRankUpChoice(AbilityNames(learnable_kinds), game.level().player(),
			upgradable_indices);

	int learnable_count = static_cast<int>(learnable_kinds.size());
	int option_count = learnable_count + static_cast<int>(upgradable_indices.size());
	int choice = choice_reader_.Read(option_count);
	if (choice <= 0) {
		return false;
	}
	if (choice <= learnable_count){ 
		command = Command(CommandType::kLearnAbility, learnable_kinds[choice - 1]);
	} else {
		command = Command(CommandType::kUpgradeAbility,
				upgradable_indices[choice - learnable_count - 1]);
	}
	return true;
}

bool CommandReader::ReadAbilityUse(const Level& level, int ability_index, Command& command) {
	const Robot& player = level.player();
	if (ability_index >= player.ability_count()) {
		renderer_.ShowNotice(Notice::kNoSuchAbility);
		return false;
	}
	AbilityTarget target;
	if (!ReadTarget(level, player.ability_at(ability_index), target)) {
		return false;
	}
	command = Command(CommandType::kUseAbility, ability_index, target);
	return true;
}

bool CommandReader::ReadItemUse(const Level& level, Command& command){
	const Inventory& inventory = *level.player().inventory();
	if (inventory.count() == 0) {
		renderer_.ShowNotice(Notice::kInventoryEmpty);
		return false;
	}
	renderer_.ShowInventory(inventory);
	int choice = choice_reader_.Read(inventory.count());
	if (choice <= 0)
		return false;
	command = Command(CommandType::kUseItem, choice - 1);
	return true;
}

bool CommandReader::ReadTarget(const Level& level, const Ability& ability, AbilityTarget& target) {
	if (ability.TargetType() == AbilityTargetType::kRobot) {
		renderer_.ShowTargetChoice(level);
		int robot_index = choice_reader_.Read((int)level.robots().size() - 1);
		if (robot_index <= 0)
			return false;
		target.robot_index = robot_index;
	} else if (ability.TargetType() == AbilityTargetType::kCell) {
		renderer_.ShowCellPrompt();
		if (!input_.ReadCell(target.cell_x, target.cell_y)) {
			renderer_.ShowNotice(Notice::kInvalidChoice);
			return false;
		}
		if (target.cell_x == -1) // -1 -1 это отмена
			return false;
	}
	return true;
}

std::vector<std::string> CommandReader::AbilityNames(const std::vector<int>& ability_kinds) const{
	std::vector<std::string> names;
	for (int kind : ability_kinds) {
		names.push_back(ability_factory_.NameOf(kind));
	}
	return names;
}