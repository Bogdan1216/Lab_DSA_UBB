#include "Map.h"
#include "MapIterator.h"
#include <exception>
using namespace std;

// Best case: Theta(1) - the first position is occupied
// Worst case: Theta(capacity) - the table is empty or the first occupied position is near the end
// Total complexity: O(capacity)
MapIterator::MapIterator(const Map& d) : map(d)
{
	//TODO - Implementation
	this->first();
}


// Best case: Theta(1) - the first position is occupied
// Worst case: Theta(capacity) - the table is empty or the first occupied position is near the end
// Total complexity: O(capacity)
void MapIterator::first() {
	//TODO - Implementation
	this->currentPosition = 0;

	while (this->currentPosition < this->map.capacity &&
		   this->map.states[this->currentPosition] != Map::OCCUPIED) {
		this->currentPosition++;
		   }
}


// Best case: Theta(1) - the next position is occupied
// Worst case: Theta(capacity) - the next occupied position is far away or does not exist
// Total complexity: O(capacity)
void MapIterator::next() {
	//TODO - Implementation
	if (!this->valid()) {
		throw exception();
	}

	this->currentPosition++;

	while (this->currentPosition < this->map.capacity &&
		   this->map.states[this->currentPosition] != Map::OCCUPIED) {
		this->currentPosition++;
		   }
}

// Best case: Theta(1)
// Worst case: Theta(1)
// Total complexity: Theta(1)
TElem MapIterator::getCurrent(){
	//TODO - Implementation
	if (!this->valid()) {
		throw exception();
	}

	return this->map.elements[this->currentPosition];
}



// Best case: Theta(1)
// Worst case: Theta(1)
// Total complexity: Theta(1)
bool MapIterator::valid() const {
	//TODO - Implementation
	return this->currentPosition < this->map.capacity &&
		   this->map.states[this->currentPosition] == Map::OCCUPIED;
}



