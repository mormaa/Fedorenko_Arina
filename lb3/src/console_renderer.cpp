#include "console_renderer.h"

#include <iostream>

#include "file_style.h"
#include "standard_style.h"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

namespace{
	//флаг винды который включает цвета в консоли
	constexpr unsigned long kEnableConsoleColors = 0x0004; 
 
	const char* const kPlayerName= "KaiAngel";
	const char* const kEnemyName = "9Mice";
}
template <typename Style>
ConsoleRenderer<Style>::ConsoleRenderer(const Style& style) : style_(style){
#ifdef _WIN32
	//русские буквы и цвета в консоли виндовс
	SetConsoleOutputCP(CP_UTF8);
	HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
	DWORD console_mode = 0;
	if (GetConsoleMode(console, &console_mode)){
		SetConsoleMode(console, console_mode | kEnableConsoleColors);
	}
#endif
}

//бебебе
template <typename Style>
void ConsoleRenderer<Style>::ShowNotice(Notice notice) const{
	switch (notice) {
		case Notice::kControlsFileMissing:
			std::cout << "Файл управления не найден. Установлено управление по умолчанию.\n";
			break;
		case Notice::kControlsBadLine:
			std::cout << "Файл управления: неверная строка. Установлено управление по умолчанию.\n";
			break;
		case Notice::kControlsUnknownAction:
			std::cout << "Файл управления: неизвестная команда. Установлено управление по умолчанию.\n";
			break;
		case Notice::kControlsKeyRepeated:
			std::cout << "Файл управления: одна клавиша назначена на несколько команд. "
					<< "Установлено управление по умолчанию.\n";
			break;
		case Notice::kControlsActionRepeated:
			std::cout << "Файл управления: на одну команду назначено несколько клавиш. "
					<< "Установлено управление по умолчанию.\n";
			break;
		case Notice::kControlsActionMissing:
			std::cout << "Файл управления: не на все команды назначена клавиша. "
					<< "Установлено управление по умолчанию.\n";
			break;
		case Notice::kStyleFileMissing:
			std::cout << "Файл отображения не найден. Используется стандартная визуализация.\n";
			break;
		case Notice::kStyleBadLine:
			std::cout << "Файл отображения: неверная строка. Используется стандартная визуализация.\n";
			break;
		case Notice::kStyleEntryMissing:
			std::cout << "Файл отображения: заданы не все сущности во всех режимах. "
					<< "Используется стандартная визуализация.\n";
			break;
		case Notice::kLevelsFileInvalid:
			std::cout << "Файл уровней не найден или содержит ошибки.\n";
			break;
		case Notice::kGameSaved:
			std::cout << "Игра сохранена.\n";
			break;
		case Notice::kSaveFailed:
			std::cout << "Не удалось сохранить игру.\n";
			break;
		case Notice::kGameLoaded:
			std::cout << "Игра загружена.\n";
			break ;
		case Notice::kLoadFailed:
			std::cout << "Не удалось загрузить игру: файл сохранения не найден или повреждён.\n";
			break;
		case Notice::kUnknownKey:
			std::cout << "Неизвестная клавиша.\n";
			break;
		case Notice::kInvalidChoice:
			std::cout << "Неверный выбор.\n";
			break;
		case Notice::kNoSuchAbility:
			std::cout << "Такой способности пока нет.\n";
			break;
		case Notice::kInventoryEmpty:
			std::cout << "Инвентарь пуст.\n";
			break;
	}
}

template <typename Style>
void ConsoleRenderer<Style>::ShowMainMenu() const{
	std::cout << "\n=== Главное меню ===\n"
			<< "1. Новая игра\n" 
			<< "2. Загрузить игру\n"
			<< "0. Выход\n";
	ShowPrompt();
}

template <typename Style>
void ConsoleRenderer<Style>::ShowModeMenu() const {
	std::cout << "\nВыберите режим:\n"
			<< "1. Уровни из файла\n"
			<< "2. Случайные уровни\n"
			<< "3. Бесконечный режим\n"
			<< "0. Назад\n";
	ShowPrompt();
}

template <typename Style>
void ConsoleRenderer<Style>::ShowDifficultyMenu() const {
	std::cout << "\nВыберите сложность:\n"
			<< "1. Лёгкая- обычные " << kEnemyName << ", без модификаторов\n"
			<< "2. Средняя-" << kEnemyName << " на 1 ранг сильнее, 1 случайный модификатор\n"
			<< "3. Сложная- " << kEnemyName << " на 2 ранга сильнее, 2 случайных модификатора\n"
			<< "0. Назад\n";
	ShowPrompt();
}

template <typename Style>
void ConsoleRenderer<Style>::ShowDifficulty(const Difficulty& difficulty) const {
	std::cout << "\nСложность: " << DifficultyName(difficulty.level()) << ".\n";
	std::cout << "Модификаторы:";
	bool has_modifiers = false;
	for (int index = 0; index < static_cast<int>(GameModifier::kCount); ++index) {
		GameModifier modifier = static_cast<GameModifier>(index);
		if (difficulty.HasModifier(modifier)) {
			std::cout << "\n  - " << ModifierName(modifier);
			has_modifiers = true;
		}
	}
	if (!has_modifiers) {
		std::cout << " нет";
	}
	std::cout << "\n";
}


template <typename Style>
void ConsoleRenderer<Style>::ShowLevel(const Level& level, int level_number, ViewMode mode) const {
	std::cout << "\n~~~ Уровень " << level_number << "~~~ Режим отображения: "
			<< ViewModeName(mode) << "\n";
	ShowField(level, mode);
	ShowRobots(level);
	ShowLegend(mode);
}
template <typename Style>
void ConsoleRenderer<Style>::ShowControls(const KeyBindings& key_bindings, const Robot& player) const {
	std::cout << "Управление: "
			<< key_bindings.KeyFor(GameAction::kMoveUp) << "/"
			<< key_bindings.KeyFor(GameAction::kMoveLeft) << "/"
			<< key_bindings.KeyFor(GameAction::kMoveDown) << "/"
			<< key_bindings.KeyFor(GameAction::kMoveRight) << " - идти, "
			<< key_bindings.KeyFor(GameAction::kUseItem) << " - предметы, "
			<< key_bindings.KeyFor(GameAction::kSwitchView) << " - режим отображения, "
			<< key_bindings.KeyFor(GameAction::kSave) << " - сохранить, "
			<< key_bindings.KeyFor(GameAction::kLoad) << " - загрузить, "
			<< key_bindings.KeyFor(GameAction::kQuitToMenu) << " - выйти в меню\n";
	std::cout << "Способности:\n";
	for (int index = 0; index < player.ability_count(); ++index) {
		GameAction action = static_cast<GameAction>(static_cast<int>(GameAction::kAbility1) + index);
		const Ability& ability = player.ability_at(index);
		std::cout << "  " << key_bindings.KeyFor(action) << " — " << ability.Name()
				<< " (" << ability.EnergyCost() << " энергии, улучшение "
				<< ability.UpgradeLevel() << ")\n";
	}
	ShowPrompt();
}


template <typename Style>
void ConsoleRenderer<Style>::ShowEvents(const std::vector<GameEvent>& events) const {
	for (const GameEvent& event : events) {
		ShowEvent(event); 
	}
}

template <typename Style>
void ConsoleRenderer<Style>::ShowEvent(const GameEvent& event) const {
	switch (event.type) {
		case GameEventType::kLevelStarted:
			std::cout << "\n~~~ Начался уровень "<< event.amount << " ~~~\n";
			break;
		case GameEventType::kLevelCompleted:
			std::cout << "\n~~~ Уровень " << event.amount << " пройден! ~~~\n";
			break;
		case GameEventType::kEnemiesTurnStarted:
			std::cout << "--- Ход " << kEnemyName << " ---\n";
			break;
		case GameEventType::kEnemySpawned:
			std::cout << "Завод создал нового " << kEnemyName << "!\n";
			break;
		case GameEventType::kMovementBlocked:
			std::cout << ActorName(event.by_player) << " не может двигаться (замедление).\n";
			break;
		case GameEventType::kDamageDealt:
			std::cout << ActorName(event.by_player) << " наносит " << event.amount << " урона.\n";
			break;	
		case GameEventType::kHealed:
			std::cout << ActorName(event.by_player) << " восстанавливает " << event.amount
					<< " здоровья.\n";
			break;
		case GameEventType::kCellStatusesApplied:
			std::cout << ActorName(event.by_player) << " наступает на клетку со статусами ("
					<< event.amount << ").\n";
			break;
		case GameEventType::kNotEnoughEnergy:
			std::cout << "Недостаточно энергии: нужно " << event.amount << ".\n";
			break;
		case GameEventType::kAbilityFailed:
			std::cout << "Способность не сработала (неверная цель или перегрузка).\n";
			break;
		case GameEventType::kAbilityLimitReached:
			std::cout << "Модификатор сложности: за ход можно применить только одну способность.\n";
			break;
		case GameEventType::kRankReached:
			std::cout << "\n!!! " << kPlayerName << " достиг ранга " << event.amount << " !!!\n";
			break;
		case GameEventType::kAbilityLearned:
			std::cout << "Получена способность: " << event.name << ".\n";
			break;
		case GameEventType::kAbilityUpgraded:
			std::cout << "Улучшена способность: " << event.name << ".\n";
			break;
		case GameEventType::kNothingToChoose:
			std::cout << "Новых способностей и улучшений нет.\n";
			break;
		case GameEventType::kItemUsed:
			std::cout << kPlayerName << " использует: " << event.name << ".\n";
			break;
		case GameEventType::kRandomStatusApplied: 
			std::cout << "Модификатор сложности: на " << kPlayerName << " наложен статус " << event.name << ".\n";
			break;
	}
}

template <typename Style>
void ConsoleRenderer<Style>::ShowStartingAbilityChoice(
		const std::vector<std::string>& ability_names) const {
	std::cout << "\nВыберите стартовую способность:\n";
	for (int index = 0; index < static_cast<int>(ability_names.size()); ++index) {
		std::cout << "  " << index + 1 << ". " << ability_names[index] << "\n";
	}
	ShowPrompt();
}

//cначала идут новые способности, потом улучшения
template <typename Style>
void ConsoleRenderer<Style>::ShowRankUpChoice(const std::vector<std::string>& new_ability_names,
		const Robot& player, const std::vector<int>& upgradable_indices) const {
	std::cout << "\nВыберите награду за новый ранг:\n";
	int number = 1;
	for (const std::string& name : new_ability_names) {
		std::cout << "  " << number << ". Новая способность: " << name << "\n";
		++number;
	}
	for (int ability_index : upgradable_indices) {
		const Ability& ability = player.ability_at(ability_index);
		std::cout << "  " << number << ". Улучшить: " << ability.Name()	
				<< " (сейчас улучшение " << ability.UpgradeLevel() << ")\n";
		++number;
	}
	ShowPrompt();
}

template <typename Style>
void ConsoleRenderer<Style>::ShowTargetChoice(const Level& level) const {
	std::cout << "Выберите цель (0 — отмена):\n";
	const std::vector<Robot>& robots = level.robots();
	for (int index = 0; index < static_cast<int>(robots.size()); ++index) {
		const Robot& robot = robots[index];
		if (index == level.player_index() || !robot.is_alive()) {
			continue;
		}
		std::cout << "  " << index << ". " << (robot.is_friendly() ? "angel" : kEnemyName)
				<< ", здоровье " << robot.health() << ", клетка (" << robot.x() << ", "
				<< robot.y() << ")\n";
	}
	ShowPrompt();
}

template <typename Style>
void ConsoleRenderer<Style>::ShowCellPrompt() const {
	std::cout << "Введите x и y клетки для телепортации (-1 -1 -- отмена): ";
}

template <typename Style>
void ConsoleRenderer<Style>::ShowInventory(const Inventory& inventory) const {
	std::cout << "Выберите предмет (0 - отмена):\n";
	for (int index = 0; index < inventory.count(); ++index) {
		std::cout << "  " << index + 1 << ". " << inventory.item_at(index).Name() << "\n";
	}
	ShowPrompt();
}


template <typename Style>
void ConsoleRenderer<Style>::ShowGameResult(GameState state) const {
	if (state == GameState::kVictory) {
		std::cout << "\n!!!VIPERR COMEBACK!!!\n";
	} else {
		std::cout << "\nVIPERR IS DEAD...\n";
	}
}

template <typename Style>
void ConsoleRenderer<Style>::ShowField(const Level& level, ViewMode mode) const {
	const GameField& field = level.field();
	std::cout << "   ";
	for (int x = 0; x < field.width(); ++x) {
		std::cout << x % 10;
	}
	std::cout << "\n";
	for (int y = 0; y < field.height(); ++y) {
		if (y < 10) {
			std::cout << " ";
		}
		std::cout << y << " ";
		for (int x = 0; x < field.width(); ++x) {
			EntityKind kind = EntityAt(level, x, y);
			PrintSymbol(style_.Symbol(kind, mode), style_.Color(kind, mode));
		}
		std::cout << "\n";
	}
}

template <typename Style>
void ConsoleRenderer<Style>::ShowRobots(const Level& level) const {
	const std::vector<Robot>& robots = level.robots();
	for (int index = 0; index < static_cast<int>(robots.size()); ++index) {
		const Robot& robot = robots[index];
		if (!robot.is_alive()) {
			continue;
		}
		if (index == level.player_index()) {
			std::cout << "[" << kPlayerName << "] ";
		} else {
			std::cout << "[" << (robot.is_friendly() ? "Союзник" : kEnemyName) << " " << index << "] ";
		}
		std::cout << "здоровье " << robot.health() << "/" << robot.max_health()
				<< ", энергия " << robot.energy() << "/" << robot.max_energy()
				<< ", атака " << robot.attack()
				<< ", ранг " << robot.rank();
		if (index == level.player_index()) {
			std::cout << " (опыт " << robot.exp() << "/" << robot.exp_to_next_rank() << ")";
		}
		std::cout << ", клетка (" << robot.x() << ", " << robot.y() << ")";
		for (int status_index = 0; status_index < robot.status_count(); ++status_index) {
			std::cout << (status_index == 0 ? "  [" : ", ") << robot.status_at(status_index).Name();
			if (status_index == robot.status_count() - 1) {
				std::cout << "]";
			}
		}
		std::cout << "\n";
	}
}


template <typename Style>
void ConsoleRenderer<Style>::ShowLegend(ViewMode mode) const {
	std::cout << "Обозначения:";
	for (int index = 0; index < static_cast<int>(EntityKind::kCount); ++index) {
		EntityKind kind = static_cast<EntityKind>(index);
		std::cout << (index == 0 ? " " : ", ");
		PrintSymbol(style_.Symbol(kind, mode), style_.Color(kind, mode));
		std::cout << " — " << EntityName(kind);
	}
	std::cout << "\n";
}

template <typename Style>
void ConsoleRenderer<Style>::ShowPrompt() const {
	std::cout << "> ";
}

//сначала роботы, заводы, клетка
template <typename Style>
EntityKind ConsoleRenderer<Style>::EntityAt(const Level& level, int x, int y) const {
	const std::vector<Robot>& robots = level.robots();
	for (int index = 0; index < static_cast<int>(robots.size()); ++index) {
		const Robot& robot = robots[index];
		if (!robot.is_alive() || robot.x() != x || robot.y() != y) {
			continue;
		}
		if (index == level.player_index()) {
			return EntityKind::kPlayer;
		}
		return robot.is_friendly() ? EntityKind::kAlly : EntityKind::kEnemy;
	}
	for (const Factory& factory : level.factories()) {
		if (factory.Occupies(x, y)) {
			return EntityKind::kFactory ;
		}
	}
	const GameField& field = level.field();
	if (!field.IsPassable(x, y)) {
		return EntityKind::kWall;
	}
	if (field.CellAt(x, y).status_count() > 0) {
		return EntityKind::kStatusCell;
	}
	int cost = field.CostXY(x, y);
	if (cost == 1) {
		return EntityKind::kFloor;
	}
	if (cost == 2) {
		return EntityKind::kSlowFloor;
	}
	return EntityKind::kVerySlowFloor;
}


template <typename Style>
void ConsoleRenderer<Style>::PrintSymbol(char symbol, TextColor color) const {
	if (color == TextColor::kDefault) {
		std::cout << symbol;
		return;
	}
	std::cout << ColorCode(color) << symbol << ColorCode(TextColor::kDefault);
}

template <typename Style>
const char* ConsoleRenderer<Style>::ColorCode(TextColor color) const {
	switch (color) {
		case TextColor::kRed:
			return "\033[91m";
		case TextColor::kGreen:
			return "\033[92m";
		case TextColor::kYellow:
			return "\033[93m";
		case TextColor::kBlue:
			return "\033[94m";
		case TextColor::kMagenta:
			return "\033[95m";
		case TextColor::kCyan:
			return "\033[96m";
		case TextColor::kWhite:
			return "\033[97m";
		default:
			return "\033[0m";
	}
}


template <typename Style>
const char* ConsoleRenderer<Style>::ActorName(bool by_player) const {
	return by_player ? kPlayerName : kEnemyName;
}

template <typename Style>
const char* ConsoleRenderer<Style>::EntityName(EntityKind kind) const {
	switch (kind) {
		case EntityKind::kPlayer:
			return kPlayerName;
		case EntityKind::kAlly:
			return "angel";
		case EntityKind::kEnemy:
			return kEnemyName;
		case EntityKind::kFactory:
			return "завод";
		case EntityKind::kWall:
			return "стена";
		case EntityKind::kSlowFloor:
			return "медленная клетка";
		case EntityKind::kVerySlowFloor:
			return "очень медленная клетка";
		case EntityKind::kStatusCell:
			return "клетка со статусами";
		default:
			return "клетка";
	}
}
template <typename Style>
const char* ConsoleRenderer<Style>::ViewModeName(ViewMode mode) const {
	switch (mode) {
		case ViewMode::kHighlightEnemies:
			return "подсветка 9Mice";
		case ViewMode::kHighlightImpassable:
			return "подсветка непроходимых клеток";
		case ViewMode::kHighlightStatusCells:
			return "подсветка клеток со статусами";
		default:
			return "стандартный";
	}
}


template <typename Style>
const char* ConsoleRenderer<Style>::ModifierName(GameModifier modifier) const {
	switch (modifier) {
		case GameModifier::kOneAbilityPerTurn:
			return "за ход можно применить только одну способность";
		case GameModifier::kRandomStatusEachTurn:
			return "каждый ход на KaiAngel накладывается случайный статус";
		case GameModifier::kStatusesKeptBetweenLevels:
			return "статусы не снимаются при переходе на новый уровень";
		default:
			return "нельзя улучшать способности при повышении ранга";
	}
}

template <typename Style>
const char* ConsoleRenderer<Style>::DifficultyName(DifficultyLevel level) const {
	switch (level) {
		case DifficultyLevel::kEasy:
			return "лёгкая";
		case DifficultyLevel::kNormal:
			return "средняя";
		default:
			return "сложная";
	}
}

//шаблон компилируется для двух видов визуализации
template class ConsoleRenderer<StandardStyle>;
template class ConsoleRenderer<FileStyle>;