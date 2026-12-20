#include "game_session.h"

#include <utility>

GameSession::GameSession(const IRenderer& renderer, ConsoleInput& input,
		const KeyBindings& key_bindings, const GameLoader& loader, const std::string& save_path)
		: renderer_(renderer),
		input_(input),
		key_bindings_(key_bindings),
		loader_(loader),
		command_reader_(renderer, input),
		save_path_(save_path),
		view_mode_(ViewMode::kStandard),
		quit_requested_(false) {}

void GameSession::PlayNew(std::unique_ptr<IGame> game) {
	game_ = std::move(game);
	renderer_.ShowDifficulty(game_->difficulty());
	Play();
}

void GameSession::PlaySaved() {
	if (LoadGame()) {
		Play();
	}
}

void GameSession::Play() {
	view_mode_ = ViewMode::kStandard;
	quit_requested_ = false;
	while (!quit_requested_ && !game_->IsFinished() && !input_.IsClosed()) {
		renderer_.ShowEvents(game_->TakeEvents());
		PlayStep();
	}
	renderer_.ShowEvents(game_->TakeEvents());
	if (game_->IsFinished()) {
		renderer_.ShowLevel(game_->level(), game_->level_number(), view_mode_); 
		renderer_.ShowGameResult(game_->state());
	}
	game_.reset();
}

void GameSession::PlayStep() {
	switch (game_->state()) {
		case GameState::kChoosingStartingAbility:
			ChooseStartingAbility();
			break;
		case GameState::kChoosingUpgrade:
			ChooseRankUp();
			break;
		default:
			PlayerAction();
			break;
	}
}

void GameSession::ChooseStartingAbility() {
	Command command;
	if (command_reader_.ReadStartingAbility(command)) {
		game_->Execute(command);
	}
}


void GameSession::ChooseRankUp() {
	Command command;
	if (command_reader_.ReadRankUpChoice(*game_, command)) {
		game_->Execute(command);
	}
}

void GameSession::PlayerAction() {
	renderer_.ShowLevel(game_->level(), game_->level_number(), view_mode_);
	renderer_.ShowControls(key_bindings_, game_->level().player());
	GameAction action = GameAction::kSwitchView;
	if (input_.ReadAction(action)) {
		HandleAction(action);
	} else if (!input_.IsClosed()) {
		renderer_.ShowNotice(Notice::kUnknownKey) ;
	}
}

void GameSession::HandleAction(GameAction action) {
	switch (action) {
		case GameAction::kMoveUp:
			Move(0, -1);
			break;
		case GameAction::kMoveDown:
			Move(0, 1);
			break;
		case GameAction::kMoveLeft:
			Move(-1, 0);
			break;
		case GameAction::kMoveRight:
			Move(1, 0);
			break;
		case GameAction::kAbility1:
		case GameAction::kAbility2:
		case GameAction::kAbility3:
		case GameAction::kAbility4:
			UseAbility((int)action - (int)GameAction::kAbility1); // 0, 1, 2 или 3
			break;
		case GameAction::kUseItem:
			UseItem();
			break;
		case GameAction::kSwitchView:
			SwitchViewMode();
			break;
		case GameAction::kSave:
			SaveGame();
			break;
		case GameAction::kLoad:
			LoadGame();
			break;
		case GameAction::kQuitToMenu:
			quit_requested_ = true;
			break;
		default:
			break;
	}
}
void GameSession::Move(int dx, int dy) {
	game_->Execute(Command(CommandType::kMove, dx, dy));
}

void GameSession::UseAbility(int ability_index) {
	Command command;
	if (command_reader_.ReadAbilityUse(game_->level(), ability_index, command)) {
		game_->Execute(command);
	}
}

void GameSession::UseItem() {
	Command command;
	if (command_reader_.ReadItemUse(game_->level(), command)) {
		game_->Execute(command);
	}
}

//режимы переключаются по кругу
void GameSession::SwitchViewMode() {
	int mode = (int)view_mode_ + 1;
	if (mode == (int)ViewMode::kCount)
		mode = 0;
	view_mode_ = (ViewMode)mode;
}

void GameSession::SaveGame() {
	if (saver_.Save(*game_, save_path_))
		renderer_.ShowNotice(Notice::kGameSaved);
	else
		renderer_.ShowNotice(Notice::kSaveFailed);
}


//если загрузить не получилось старая игра остаётся как была
bool GameSession::LoadGame() {
	std::unique_ptr<IGame> loaded = loader_.Load(save_path_);
	if (!loaded) {
		renderer_.ShowNotice(Notice::kLoadFailed);
		return false;
	}
	game_ = std::move(loaded);
	renderer_.ShowNotice(Notice::kGameLoaded);
	renderer_.ShowDifficulty(game_->difficulty());
	return true;
}