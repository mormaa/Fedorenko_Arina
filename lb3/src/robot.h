#ifndef GAME_ROBOT_H_
#define GAME_ROBOT_H_

#include <memory>
#include <vector>

#include "ability.h"
#include "ability_target.h"
#include "gamefield.h"
#include "inventory.h"
#include "status.h"

class Robot {
public:
	//сколько энергии тратит столкновение с другим роботом
	static const int kInteractCost = 10;

	Robot(int max_health, int attack, int max_energy, int speed);

	Robot(Robot&&) = default;
	Robot& operator=(Robot&&) = default;
	Robot(const Robot&) = delete;
	Robot& operator=(const Robot&) = delete;

	int health() const;
	int max_health() const ;
	int attack() const;  // атака с учетом статусов
	int base_attack() const;  // атака без статусов
	int energy() const;
	int max_energy() const;
	int exp() const;
	int exp_to_next_rank() const;
	int rank() const;
	bool is_friendly() const;
	bool is_alive() const;
	int speed() const;
	int remaining_speed() const;
	int x() const;
	int y() const;

	void set_health(int value);
	void set_max_health(int value);
	void set_energy(int value);
	void set_max_energy(int value);  
	void set_attack(int value);
	void set_friendly(bool value);
	void set_exp(int value);

	//восстанавливает ранг и опыт
	void RestoreProgress(int rank, int exp, int exp_to_next_rank);

	void Heal(int amount);
	void TakeDamage(int amount);
	void AddExp(int amount);

	//атака врага или лечение ангела при столкновении
	bool Interact(Robot& other);

	bool SetPosition(int x, int y, const GameField& field);
	//расстояние в клетках, шаг по диагонали считается за одну клетку
	int DistanceTo(int x, int y) const;
	bool Move(int dx, int dy, const GameField& field, std::vector<Robot>& robots);
	bool IsMovementBlocked() const;
	void ResetSpeed();

	void AddAbility(std::unique_ptr<Ability> ability);
	int ability_count() const;
	const Ability& ability_at(int index) const;
	Ability& ability_at(int index);
	bool UseAbility(int ability_index, const GameField& field,
			std::vector<Robot>& robots, const AbilityTarget& target);

	void ApplyStatus(std::unique_ptr<Status> status);
	int status_count() const;
	const Status& status_at(int index) const ;
	void ClearStatuses();
	void OnTurnEnd();

	void GiveInventory();
	Inventory* inventory();
	const Inventory* inventory() const;

	void RestoreEnergy();

private:
	void RemoveExpiredStatuses();
	void LevelUp();

	int health_;
	int max_health_;
	int attack_;
	int energy_;
	int max_energy_;
	int exp_;
	int exp_to_next_rank_;
	int rank_;
	bool friendly_;

	int speed_;
	int remaining_speed_;

	int x_;
	int y_;

	std::vector<std::unique_ptr<Ability>> abilities_;
	std::vector<std::unique_ptr<Status>> statuses_;
	std::unique_ptr<Inventory> inventory_;
};

#endif