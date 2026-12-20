#ifndef GAME_ITEM_PICKUP_H_
#define GAME_ITEM_PICKUP_H_

#include <memory>

#include "item.h"
#include "status.h"

//статус получение предмета
class ItemPickup : public Status {
public:
	explicit ItemPickup(std::shared_ptr<const Item> item) ;

	StatusId Id() const override;
	std::string Name() const override;
	void OnApply(Robot& owner) override;
	bool IsExpired() const override;

	std::unique_ptr<Status> Clone() const override;

	const Item& item() const;  

protected:
	void Combine(const Status& other) override;

private:
	std::shared_ptr<const Item> item_;
};

#endif