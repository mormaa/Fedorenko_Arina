#ifndef GAME_VIEW_MODE_H_
#define GAME_VIEW_MODE_H_

//режим отображения поля
enum class ViewMode {
	kStandard,    
	kHighlightEnemies,   
	kHighlightImpassable,  
	kHighlightStatusCells, 
	kCount    // колво режимов
};  

#endif