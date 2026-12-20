#include "random_level_generator.h"
#include "attack_potion.h"
#include "energy_potion.h"
#include "health_potion.h"
#include "item_pickup.h"

#include <algorithm>
#include <cstdlib>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

const int kStartX = 1;
const int kStartY = 1;

RandomLevelGenerator::RandomLevelGenerator(int width, int height, int enemy_rank_bonus)
		: width_(width),  height_(height), enemy_builder_(enemy_rank_bonus) {}

Level RandomLevelGenerator::CreateLevel(int level_number, Robot player) const {
	Level level(width_, height_);
	BuildTerrain(level);

	player.SetPosition(kStartX, kStartY, level.field());
	level.robots().push_back(move(player));

	RemoveUnreachableCells(level);
	PlaceFactory(level, level_number);
	PlaceEnemies(level, level_number);
	PlaceCellStatuses(level, level_number);
	return level;
}

//стены по краям, внутри случайно: 12% стен, 6% клеток 2, 3% 3
void RandomLevelGenerator::BuildTerrain(Level& level) const {
	GameField& field = level.field();
	for (int y = 0; y < field.height(); y++) {
		for (int x = 0; x < field.width(); x++) {
			if (x == 0 || y == 0 || x == field.width() - 1 || y == field.height() - 1) {
				field.SetWall(x, y);
				continue;
			}
			// вокруг старта оставляем свободно
			if (abs(x - kStartX) <= 1 && abs(y - kStartY) <= 1)
				continue;
			int roll = rand() % 100;
			if (roll < 12)
				field.SetWall(x, y);
			else if (roll < 18)
				field.SetCost(x, y, 2);
			else if (roll < 21)
				field.SetCost(x, y, 3);
		}
	}
}

//обход в ширину от старта. все клетки, до которых дойти нельзя, становятся стенами
void RandomLevelGenerator::RemoveUnreachableCells(Level& level) const {
	GameField& field = level.field();
	vector<vector<bool>> reached(field.height(), vector<bool>(field.width(), false));
	int step_x[4] = {1, -1, 0, 0};
	int step_y[4] = {0, 0, 1, -1};

	queue<pair<int, int>> q;
	reached[kStartY][kStartX] = true;
	q.push({kStartX, kStartY});
	while (!q.empty()) {
		int cur_x = q.front().first;
		int cur_y = q.front().second;
		q.pop();
		for (int i = 0; i < 4; i++) {
			int x = cur_x + step_x[i];
			int y = cur_y + step_y[i];
			if (field.IsPassable(x, y) && !reached[y][x]) {
				reached[y][x] = true;
				q.push({x, y});
			}
		}
	}

	for (int y = 0; y < field.height(); y++)
		for (int x = 0; x < field.width(); x++)
			if (field.IsPassable(x, y) && !reached[y][x])
				field.SetWall(x, y);
}

void RandomLevelGenerator::PlaceFactory(Level& level, int level_number) const {
	GameField& field = level.field();
	// период 9 ходов, каждые 2 уровня на 1 меньше, но не меньше 6
	int period = max(6, 9 - (level_number - 1) / 2);

	// пробуем 200 раз найти место для завода 2 на 2 подальше от игрока
	for (int attempt = 0; attempt < 200; attempt++) {
		int fx = 1 + rand() % (field.width() - 3);
		int fy = 1 + rand() % (field.height() - 3);
		bool fits = true;
		for (int y = fy; y < fy + 2; y++) {
			for (int x = fx; x < fx + 2; x++) {
				int distance = max(abs(x - kStartX), abs(y - kStartY));
				if (!field.IsPassable(x, y) || level.IsCellOccupied(x, y) || distance < 5)
					fits = false;
			}
		}
		if (!fits)
			continue;

		for (int y = fy; y < fy + 2; y++)
			for (int x = fx; x < fx + 2; x++)
				field.SetWall(x, y);
		level.factories().push_back(Factory(fx, fy, period, 0));
		RemoveUnreachableCells(level);
		return;
	}
}

void RandomLevelGenerator::PlaceEnemies(Level& level, int level_number) const {
	//на каждом уровне врагов на 1 больше, но не больше 6
	int count = min(1 + level_number, 6);
	for (int i = 0; i < count; i++) {
		int x, y;
		//сначала ищем клетку подальше от игрока, потом поближе
		if (!FindFreeCell(level, 5, x, y) && !FindFreeCell(level, 3, x, y) && !FindFreeCell(level, 1, x, y))
			return;
		Robot enemy = enemy_builder_.Create(level_number);
		enemy.SetPosition(x, y, level.field());
		level.robots().push_back(move(enemy));
	}
}

//чем дальше уровень тем меньше пустых клеток и больше клеток с двумя статусами
void RandomLevelGenerator::PlaceCellStatuses(Level& level, int level_number) const {
	GameField& field = level.field();
	int no_status = max(42, 70 - 8 * (level_number - 1));
	int two_statuses =  min(18, 5 + 3 * (level_number - 1));
	int one_status = 100 - no_status - two_statuses;

	for (int y = 1; y < field.height() - 1; y++) {
		for (int x = 1; x < field.width() - 1; x++) {
			if (!field.IsPassable(x, y) || level.IsCellOccupied(x, y))
				continue;
			int roll = rand() % 100;
			int count = 2;
			if (roll < no_status)
				count = 0;
			else if (roll < no_status + one_status)
				count = 1;
			for (int i = 0; i < count; i++) 
				AddRandomCellStatus(field.CellAt(x, y));
		}
	}
}

void RandomLevelGenerator::AddRandomCellStatus(Cell& cell) const {
	//каждый пятый статус клетки это предмет
	if (rand() % 5 == 0)
		cell.AddStatus(make_unique<ItemPickup>(CreateRandomItem()));
	else
		cell.AddStatus(status_factory_.CreateRandom());
}

bool RandomLevelGenerator::FindFreeCell(const Level& level, int min_distance, int& x, int& y) const {
	const GameField& field = level.field();  
	for (int attempt = 0; attempt < 200; attempt++) {
		int cell_x = 1 + rand() % (field.width() - 2);
		int cell_y = 1 + rand() % (field.height() - 2);
		int distance = max(abs(cell_x - kStartX), abs(cell_y - kStartY));
		if (field.IsPassable(cell_x, cell_y) && !level.IsCellOccupied(cell_x, cell_y) && distance >= min_distance) {
			x = cell_x;
			y = cell_y;
			return true;
		}
	}
	return false;
}

shared_ptr<const Item> RandomLevelGenerator::CreateRandomItem() const {
	int kind = rand() % 3;
	if (kind == 0)
		return make_shared<HealthPotion>(30);
	else if (kind == 1)
		return make_shared<EnergyPotion>(25);
	else
		return make_shared<AttackPotion>(10, 3);
}