#include "file_style.h"
#include "text_line_reader.h"

#include <fstream>
#include <sstream>

FileStyle::FileStyle()
		: entity_names_({"player", "ally", "enemy", "factory", "wall",
				"floor", "slow_floor", "very_slow_floor", "status_cell"}),
		mode_names_({"standard", "enemies", "walls", "statuses"}),
		color_names_({"default", "red", "green", "yellow", "blue", "magenta", "cyan", "white"}),
		symbols_(9, std::vector<char>(4, '.')),
		colors_(9, std::vector<TextColor>(4, TextColor::kDefault)) {}

bool FileStyle::LoadFromFile(const std::string& path, Notice& problem) {
	std::ifstream file(path);
	if (!file) {
		problem = Notice::kStyleFileMissing;
		return false;
	}
	int entity_count = entity_names_.size();
	int mode_count = mode_names_.size();
	//пока символ не задан, там стоит 0
	symbols_.assign(entity_count, std::vector<char>(mode_count, 0));
	colors_.assign(entity_count, std::vector<TextColor>(mode_count, TextColor::kDefault));

	TextLineReader reader(file);
	std::istringstream words;
	while (reader.ReadLine(words)) {
		std::string entity_name, mode_name, symbol, color_name;
		words >> entity_name >> mode_name >> symbol >> color_name;
		int entity = entity_names_.IndexOf(entity_name);
		int mode = mode_names_.IndexOf(mode_name);
		int color = color_names_.IndexOf(color_name);
		if (entity == -1 || mode == -1 || color == -1 || symbol.empty()) {
			problem = Notice::kStyleBadLine;
			return false;
		}
		symbols_[entity][mode] = symbol[0];
		colors_[entity][mode] = (TextColor)color;
	}

	for (int i = 0; i < entity_count; i++) {
		for (int j = 0; j < mode_count; j++) {
			if (symbols_[i][j] == 0) {
				problem = Notice::kStyleEntryMissing;
				return false;
			}
		}
	}
	return true ;
}

char FileStyle::Symbol(EntityKind kind, ViewMode mode) const {
	return symbols_[(int)kind][(int)mode];
}

TextColor FileStyle::Color(EntityKind kind, ViewMode mode) const {
	return colors_[(int)kind][(int)mode];
}