#ifndef GAME_SHIELD_H_
#define GAME_SHIELD_H_

#include "status.h"

//щит поглощает урон пока не закончится запас
class Shield : public Status {
public:
	explicit Shield(int amount);

	StatusId Id() const override ;
	std::string Name() const override;
	int AbsorbDamage(int damage) override;
	bool IsExpired() const override;

	std::unique_ptr<Status> Clone() const override;

	int amount() const;

protected:
	void Combine(const Status& other) override;

private:
	int amount_;
};

#endif