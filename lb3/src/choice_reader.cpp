#include "choice_reader.h"

ChoiceReader::ChoiceReader(const IRenderer& renderer, ConsoleInput& input)
		: renderer_(renderer), input_(input) {}

int ChoiceReader::Read(int max_choice) {
	int choice  = input_.ReadNumber();
	if (choice < 0 || choice > max_choice) {
		if (!input_.IsClosed()) {
			renderer_.ShowNotice(Notice::kInvalidChoice) ;
		}
		return -1;
	}
	return choice;
}