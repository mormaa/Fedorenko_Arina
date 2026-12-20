#ifndef GAME_RENDERER_H_
#define GAME_RENDERER_H_

#include <string>
#include <vector>

#include "difficulty.h"
#include "game_event.h"
#include "game_state.h"
#include "inventory.h"
#include "key_bindings.h"
#include "level.h"
#include "notice.h"
#include "robot.h"
#include "view_mode.h"

//интерфейс визуализации
class IRenderer {
public:
	virtual ~IRenderer()=default;

	virtual void ShowNotice(Notice notice) const = 0;

	virtual void ShowMainMenu() const = 0;
	virtual void ShowModeMenu() const = 0;
	virtual void ShowDifficultyMenu() const = 0;
	virtual void ShowDifficulty(const Difficulty& difficulty) const = 0;

	virtual void ShowLevel(const Level& level, int level_number, ViewMode mode) const = 0;
	virtual void ShowControls(const KeyBindings& key_bindings, const Robot& player) const = 0;
	virtual void ShowEvents(const std::vector<GameEvent>& events) const = 0;

	virtual void ShowStartingAbilityChoice(const std::vector<std::string>& ability_names) const = 0;
	virtual void ShowRankUpChoice(const std::vector<std::string>& new_ability_names,
			const Robot& player, const std::vector<int>& upgradable_indices) const = 0;
	virtual void ShowTargetChoice(const Level& level) const = 0;
	virtual void ShowCellPrompt() const = 0;
	virtual void ShowInventory(const Inventory& inventory) const = 0;

	virtual void ShowGameResult(GameState state) const = 0;
};

#endif