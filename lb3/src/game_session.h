#ifndef GAME_GAME_SESSION_H_
#define GAME_GAME_SESSION_H_

#include <memory>
#include <string>

#include "command_reader.h"
#include "console_input.h"
#include "game_action.h"
#include "game_loader.h"
#include "game_saver.h"
#include "igame.h"
#include "key_bindings.h"
#include "renderer.h"
#include "view_mode.h"

//одна партия: передаёт действия игрока в игру и показывает результат, 
//здесь же сохранение, загрузка, смена режима отображения и выход в меню
class GameSession {	
public:
	GameSession(const IRenderer& renderer, ConsoleInput& input, const KeyBindings& key_bindings,
			const GameLoader& loader, const std::string& save_path);

	//играет новую игру, Start уже вызван
	void PlayNew(std::unique_ptr<IGame> game);
	//загружает игру из файла сохранения и играет её
	void PlaySaved();

private:
	void Play();
	void PlayStep();

	void ChooseStartingAbility();
	void ChooseRankUp();
	void PlayerAction();
	void HandleAction(GameAction action);

	void Move(int dx, int dy);
	void UseAbility(int ability_index);
	void UseItem();
	void SwitchViewMode();
	void SaveGame();
	//при ошибке текущая игра не меняется
	bool LoadGame();

	const IRenderer& renderer_;
	ConsoleInput& input_;
	const KeyBindings& key_bindings_;
	const GameLoader& loader_;
	GameSaver saver_;  
	CommandReader command_reader_;
	std::string save_path_;

	std::unique_ptr<IGame> game_;
	ViewMode view_mode_;
	bool quit_requested_;
};

#endif