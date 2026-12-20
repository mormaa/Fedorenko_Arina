#ifndef GAME_OVERLOAD_H_
#define GAME_OVERLOAD_H_

#include "status.h"	

//перегрузка: срывает одну попытку применить способность
class Overload : public Status {
public:
	Overload();

	StatusId Id() const override;
	std::string Name() const override;
	bool BlocksAbility() const override;
	void ConsumeAbilityBlock() override;
	bool IsExpired() const override;

	std::unique_ptr<Status> Clone() const override;

protected:
	void Combine(const Status& other) override;

private:
	bool consumed_;
};

#endif