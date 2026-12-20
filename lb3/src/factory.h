#ifndef GAME_FACTORY_H_
#define GAME_FACTORY_H_

class Factory {
public:
	static const int kSize = 2; 

	Factory(int x, int y, int period, int turns_since_spawn);

	int x() const;
	int y() const;
	int period() const;
	int turns_since_spawn() const;  

	bool Occupies(int cell_x, int cell_y) const;

	void EndTurn();
	bool ReadyToSpawn() const ;
	void OnSpawned();

private:
	int x_;
	int y_;
	int period_;
	int turns_since_spawn_;
};

#endif