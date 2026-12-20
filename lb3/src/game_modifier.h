#ifndef GAME_GAME_MODIFIER_H_
#define GAME_GAME_MODIFIER_H_

//модификаторы которые сложность добавляет к игре
enum class GameModifier { 
	kOneAbilityPerTurn, //одна способность один раз за ход
	kRandomStatusEachTurn,  // каждый ход на игрока накладывается случайный статус
	kStatusesKeptBetweenLevels, // статусы не снимаются при переходе на новый уровень
	kNoAbilityUpgrades,  // нельзя улучшать способности при повышении ранга
	kCount // количество модификаторов
};  

#endif