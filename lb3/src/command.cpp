#include "command.h" 

Command::Command() : type_(CommandType::kMove), index_(-1), dx_(0), dy_(0) {}

Command::Command(CommandType type, int index) : type_(type), index_(index), dx_(0), dy_(0) {}

Command::Command(CommandType type, int index, const AbilityTarget& target) 
		: type_(type), index_(index), dx_(0), dy_(0), target_(target) {}

Command::Command(CommandType type, int dx, int dy) : type_(type), index_(-1), dx_(dx), dy_(dy){}

CommandType Command::type() const {
	return type_;
}
int Command::index() const {
	return index_; 
}

int Command::dx() const{
	return dx_;  
}

int Command::dy() const {
	return dy_;
}

const AbilityTarget& Command::target() const {
	return target_ ;
}
