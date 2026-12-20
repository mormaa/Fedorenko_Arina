#ifndef GAME_ATTACK_BOOST_H_
#define GAME_ATTACK_BOOST_H_

#include "status.h"

//усиление атаки на несколько ходов из-за зелья
class AttackBoost : public Status {
public:  
	AttackBoost(int bonus, int turns);

	StatusId Id() const override;
	std::string Name() const override;
	int OnTurnEnd() override;
	int ModifyAttack(int attack) const override;
	bool IsExpired() const override;

	std::unique_ptr<Status> Clone() const override; 

	int bonus() const;
	int turns_left() const;

protected:
	void Combine(const Status& other) override;

private:
	int bonus_;
	int turns_left_;
};

#endif