#ifndef GAME_ITEM_H_
#define GAME_ITEM_H_

#include <string>

class Robot;

class Item {
public:
	virtual ~Item() = default; 

	virtual std::string Name() const = 0;
	virtual void Use(Robot& user) const = 0;	
};

#endif