#ifndef GAME_TEXT_LINE_READER_H_
#define GAME_TEXT_LINE_READER_H_

#include <istream>
#include <sstream>
#include <string>

class TextLineReader {
public:
	explicit TextLineReader(std::istream& input);

	bool ReadLine(std::istringstream& words);
	
	bool ReadKeyLine(const std::string& key, std::istringstream& values);

private:
	std::istream& input_;
};

#endif