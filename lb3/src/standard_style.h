#ifndef GAME_STANDARD_STYLE_H_
#define GAME_STANDARD_STYLE_H_

#include "entity_kind.h"
#include "text_color.h"
#include "view_mode.h"

//стандартные символы и цвета для отображения поля
class StandardStyle {
public:
	char Symbol(EntityKind kind, ViewMode mode) const ;
	TextColor Color(EntityKind kind, ViewMode mode) const;
};

#endif  