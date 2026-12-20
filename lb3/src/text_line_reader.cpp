#include "text_line_reader.h"

TextLineReader::TextLineReader(std::istream& input) : input_(input) {}

bool TextLineReader::ReadLine(std::istringstream& words) {
	std::string line;
	while (std::getline(input_, line)) {
		std::size_t first_symbol = line.find_first_not_of(" \t\r");
		bool is_empty = first_symbol == std::string::npos;
		if (is_empty || line[first_symbol] == '#') {
			continue;
		}
		words.clear();
		words.str(line);
		return true;
	}
	return false;
}  

bool TextLineReader::ReadKeyLine(const std::string& key, std::istringstream& values) {
	if (!ReadLine(values)) {
		return false ;
	}
	std::string first_word;
	values >> first_word;
	return first_word == key;
}
