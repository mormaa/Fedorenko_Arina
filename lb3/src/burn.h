#ifndef GAME_BURN_H_
#define GAME_BURN_H_

#include "status.h"

//наносит урон в конце каждого хода, пока не закончится
class Burn : public Status {
public:
	Burn(int duration, int damage);

	StatusId Id() const override;
	std::string Name() const override;
	int OnTurnEnd() override;
	bool IsExpired() const override ;

	std::unique_ptr<Status> Clone() const override;

	int turns_left() const;
	int damage() const;

protected:
	void Combine(const Status& other) override;

private:
	int turns_left_;
	int damage_ ;
};

#endif