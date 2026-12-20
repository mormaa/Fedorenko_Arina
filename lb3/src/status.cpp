#include "status.h"

bool Status::MergeWith(const Status& other){
	if (other.Id() != Id()) {
		return false;
	}
	Combine(other);
	return true ;
}	