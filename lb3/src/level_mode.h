#ifndef GAME_LEVEL_MODE_H_
#define GAME_LEVEL_MODE_H_ 

enum class LevelMode {
	kFixed, //уровни читаются из файла
	kRandom, // фиксированное число случайных уровней
	kInfinite  // случайные уровни пока игрок жив
};

#endif