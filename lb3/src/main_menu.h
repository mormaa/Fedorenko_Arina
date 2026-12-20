#ifndef GAME_MAIN_MENU_H_
#define GAME_MAIN_MENU_H_

#include "choice_reader.h"
#include "console_input.h"
#include "difficulty_level.h"
#include "game_builder.h"
#include "game_session.h"
#include "level_mode.h"
#include "renderer.h"

class MainMenu {
public:
	MainMenu(const IRenderer& renderer, ConsoleInput& input, GameSession& session,
			const GameBuilder& builder);

	void Run();

private:
	void StartNewGame();
	bool ChooseMode(LevelMode& mode);
	bool ChooseDifficulty(DifficultyLevel& difficulty_level) ;

	const IRenderer& renderer_;
	ConsoleInput& input_;
	GameSession& session_;
	const GameBuilder& builder_;
	ChoiceReader choice_reader_;
};

#endif