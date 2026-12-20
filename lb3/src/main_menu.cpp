#include "main_menu.h"

#include <memory>
#include <utility>

#include "difficulty.h"

MainMenu::MainMenu(const IRenderer& renderer, ConsoleInput& input, GameSession& session,
		const GameBuilder& builder)
		: renderer_(renderer),
		input_(input),
		session_(session),
		builder_(builder),
		choice_reader_(renderer, input) {}

void MainMenu::Run() {
	while (!input_.IsClosed()) {
		renderer_.ShowMainMenu();
		int choice = choice_reader_.Read(2);
		if (choice == 0) // выход
			return;
		else if (choice == 1)
			StartNewGame(); 
		else if (choice == 2)
			session_.PlaySaved();
	}
}

void MainMenu::StartNewGame() {
	LevelMode mode;
	DifficultyLevel difficulty_level ;
	if (!ChooseMode(mode))
		return;
	if (!ChooseDifficulty(difficulty_level))
		return;
	std::unique_ptr<IGame> game = builder_.Create(mode, Difficulty(difficulty_level));
	if (!game) {
		renderer_.ShowNotice(Notice::kLevelsFileInvalid);
		return;
	}
	game->Start();
	session_.PlayNew(std::move(game));
}

//пункты 1 2 3 идут в том же порядке что и режимы в LevelMode
bool MainMenu::ChooseMode(LevelMode& mode) {
	renderer_.ShowModeMenu();
	int choice = choice_reader_.Read(3);
	if (choice <= 0)
		return false;
	mode = (LevelMode)(choice - 1);
	return true;
}

//1- лёгкая, 2- средняя, 3- сложная
bool MainMenu::ChooseDifficulty(DifficultyLevel& difficulty_level) {
	renderer_.ShowDifficultyMenu();
	int choice = choice_reader_.Read(3);
	if (choice <= 0)
		return false;
	difficulty_level = (DifficultyLevel)(choice - 1);
	return true;
}