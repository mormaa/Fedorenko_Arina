#include "game_saver.h"

#include <fstream>

bool GameSaver::Save(const IGame& game, const std::string& path) const {
	std::ofstream file(path);
	if (!file)
		return false;
	file << "mode " << (int)game.mode() << "\n";
	WriteDifficulty(file, game.difficulty());
	file << "level_number " << game.level_number() << "\n";
	file << "abilities_used " << game.abilities_used_this_turn() << "\n";
	level_text_.Write(file, game.level());
	return true;
}

void GameSaver::WriteDifficulty(std::ostream& output, const Difficulty& difficulty) const {
	output << "difficulty " << (int)difficulty.level();
	for (int i = 0; i < 4; i++) 
		output << " " << difficulty.HasModifier((GameModifier)i);
	output << "\n";
}