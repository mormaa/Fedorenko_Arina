#include "standard_style.h"

char StandardStyle::Symbol(EntityKind kind, ViewMode) const{
	switch (kind) {
		case EntityKind::kPlayer:
			return 'A';	
		case EntityKind::kAlly:
			return 'a';
		case EntityKind::kEnemy:
			return 'M';
		case EntityKind::kFactory:
			return 'F';  
		case EntityKind::kWall:
			return 'X';
		case EntityKind::kSlowFloor:
			return '-';
		case EntityKind::kVerySlowFloor:
			return '~';
		case EntityKind::kStatusCell: 
			return '*';
		default:
			return '.';
	}
}

//нужные клетки выделяются цветом
TextColor StandardStyle::Color(EntityKind kind, ViewMode mode) const {
	if (mode == ViewMode::kHighlightEnemies && kind == EntityKind::kEnemy) {
		return TextColor::kRed;
	}
	if (mode == ViewMode::kHighlightImpassable &&
			(kind == EntityKind::kWall || kind == EntityKind::kFactory)) {
		return TextColor::kBlue;
	}
	if (mode == ViewMode::kHighlightStatusCells && kind == EntityKind::kStatusCell) {
		return TextColor::kYellow;
	}
	return TextColor::kDefault;
}