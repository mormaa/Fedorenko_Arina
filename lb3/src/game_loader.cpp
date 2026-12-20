#include "game_loader.h"

#include <fstream>
#include <sstream>
#include <utility>
#include <vector>

GameLoader::GameLoader(const GameBuilder& builder) : builder_(builder) {}

std::unique_ptr<IGame> GameLoader::Load(const std::string& path) const {
	std::ifstream file(path);
	if (!file.is_open())
		return nullptr;
	TextLineReader reader(file);

	LevelMode mode;
	Difficulty difficulty;
	int level_number = 0;
	int abilities_used = 0;
	Level level;
	if (!ReadMode(reader, mode))
		return nullptr;
	if (!ReadDifficulty(reader, difficulty))
		return nullptr;
	if (!ReadNumber(reader, "level_number", 1, level_number) ||
			!ReadNumber(reader, "abilities_used", 0, abilities_used))
		return nullptr;
	if (!level_text_.Read(reader, level))
		return nullptr;

	//игру создаём только когда весь файл прочитан без ошибок,
	//иначе текущая игра остаётся как была
	std::unique_ptr<IGame> game = builder_.Create(mode, difficulty);
	if (game == nullptr || !game->Restore(level_number, abilities_used, std::move(level)))
		return nullptr;
	return game;
}

bool GameLoader::ReadMode(TextLineReader& reader, LevelMode& mode) const {
	int number = 0;
	//0 из файла, 1 случайные, 2 бесконечный
	if (!ReadNumber(reader, "mode", 0, number) || number > 2)
		return false;
	mode = (LevelMode)number;
	return true;
}


bool GameLoader::ReadDifficulty(TextLineReader& reader, Difficulty& difficulty) const {
	std::istringstream line;
	int number;
	if (!reader.ReadKeyLine("difficulty", line) || !(line >> number) || number < 0 || number > 2)
		return false;
	std::vector<bool> modifiers;
	for (int i = 0; i < (int)GameModifier::kCount; i++) {
		int on;
		if (!(line >> on))  
			return false ;
		modifiers.push_back(on == 1);
	}
	difficulty = Difficulty((DifficultyLevel)number, modifiers);
	return true;
}

bool GameLoader::ReadNumber(TextLineReader& reader, const std::string& key, int min_value, int& number) const {
	std::istringstream line;
	return reader.ReadKeyLine(key, line) && (line >> number) && number >= min_value;
}