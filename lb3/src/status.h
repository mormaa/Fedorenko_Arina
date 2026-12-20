#ifndef GAME_STATUS_H_
#define GAME_STATUS_H_

#include <memory>
#include <string>

#include "status_id.h"

class Robot;

//статус который накладывается на робота
class Status {
public:
	virtual ~Status() = default;

	virtual StatusId Id() const = 0;
	virtual std::string Name() const = 0;

	//вызывается один раз в момент наложения статуса на робота
	virtual void OnApply(Robot&) {}

	//возвращает урон который статус наносит в конце хода
	virtual int OnTurnEnd() { return 0; }

	//принимает урон и возвращает ту его часть, что дошла до здоровья
	virtual int AbsorbDamage(int damage) { return damage; }
	virtual int ModifyAttack(int attack) const { return attack; }

	virtual bool BlocksMovement() const { return false; }
	virtual bool BlocksAbility() const { return false; }
	virtual void ConsumeAbilityBlock() {}

	virtual bool IsExpired() const = 0;

	virtual std::unique_ptr<Status> Clone() const = 0;

	//обьединяет статусы одного вида
	bool MergeWith(const Status& other);

protected:
	virtual void Combine(const Status& other) = 0;
};

#endif