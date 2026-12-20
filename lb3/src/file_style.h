#ifndef GAME_FILE_STYLE_H_
#define GAME_FILE_STYLE_H_

#include <string>
#include <vector>

#include "entity_kind.h"
#include "name_list.h"
#include "notice.h"
#include "text_color.h"
#include "view_mode.h"

//символы и цвета для отображения поля, заданные в файле
//формат строки файла: сущность, режим, символ, цвет
class FileStyle {
public:
	FileStyle();

	//если false то файл неверный
	bool LoadFromFile(const std::string& path, Notice& problem);

	char Symbol(EntityKind kind, ViewMode mode) const;
	TextColor Color(EntityKind kind, ViewMode mode) const;

private:
	NameList entity_names_;
	NameList mode_names_;
	NameList color_names_;
	std::vector<std::vector<char>> symbols_;
	std::vector<std::vector<TextColor>> colors_;
};

#endif