#ifndef GAME_SLOW_H_
#define GAME_SLOW_H_  

#include "status.h"

//замедление запрещает передвижение на заданное число ходов
class Slow : public Status {
public:
	explicit Slow(int turns);

	StatusId Id() const override;
	std::string Name() const override;
	int OnTurnEnd() override ;
	bool BlocksMovement() const override;
	bool IsExpired() const override;

	std::unique_ptr<Status> Clone() const override;

	int turns_left() const;

protected:
	void Combine(const Status& other) override;

private:
	int turns_left_;
	//первое срабатывание конца хода не считается
	bool skip_next_turn_end_;
};

#endif