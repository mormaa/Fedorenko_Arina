#ifndef GAME_CONSOLE_RENDERER_H_
#define GAME_CONSOLE_RENDERER_H_

#include <string>
#include <vector>

#include "entity_kind.h"
#include "renderer.h"
#include "text_color.h"

//визуализация в консоли
//Style - откуда берутся символы и цвета для поля
template <typename Style>
class ConsoleRenderer : public IRenderer {
public:
	explicit ConsoleRenderer(const Style& style) ;

	void ShowNotice(Notice notice) const override;

	void ShowMainMenu() const override;
	void ShowModeMenu() const override;
	void ShowDifficultyMenu() const override;
	void ShowDifficulty(const Difficulty& difficulty) const override;

	void ShowLevel(const Level& level, int level_number, ViewMode mode) const override;
	void ShowControls(const KeyBindings& key_bindings, const Robot& player) const override;
	void ShowEvents(const std::vector<GameEvent>& events) const override;

	void ShowStartingAbilityChoice(const std::vector<std::string>& ability_names) const override;
	void ShowRankUpChoice(const std::vector<std::string>& new_ability_names,
			const Robot& player, const std::vector<int>& upgradable_indices) const override;
	void ShowTargetChoice(const Level& level) const override; 
	void ShowCellPrompt() const override;
	void ShowInventory(const Inventory& inventory) const override;

	void ShowGameResult(GameState state) const override;

private:
	void ShowEvent(const GameEvent& event) const;
	void ShowField(const Level& level, ViewMode mode) const;
	void ShowRobots(const Level& level) const ;
	void ShowLegend(ViewMode mode) const;
	void ShowPrompt() const;

	EntityKind EntityAt(const Level& level, int x, int y) const;
	void PrintSymbol(char symbol, TextColor color) const;

	const char* ColorCode(TextColor color) const;
	const char* ActorName(bool by_player) const;
	const char* EntityName(EntityKind kind) const;
	const char* ViewModeName(ViewMode mode) const;
	const char* ModifierName(GameModifier modifier) const;
	const char* DifficultyName(DifficultyLevel level) const;

	const Style& style_;
};

#endif