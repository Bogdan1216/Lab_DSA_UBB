#include <exception>
#include "BagIterator.h"
#include "Bag.h"

using namespace std;


BagIterator::BagIterator(const Bag& c): bag(c)
{
	// Best case: Theta(1)
	// Worst case: Theta(1)
	// Total complexity: Theta(1)
	//TODO - Implementation
	currentPosition = 0;
}

void BagIterator::first() {
	// Best case: Theta(1)
	// Worst case: Theta(1)
	// Total complexity: Theta(1)
	//TODO - Implementation
	currentPosition = 0;
}


void BagIterator::next() {
	// Best case: Theta(1)
	// Worst case: Theta(1)
	// Total complexity: Theta(1)
	//TODO - Implementation
	if (!valid()) {
		throw exception();
	}
	currentPosition++;
}


bool BagIterator::valid() const {
	// Best case: Theta(1)
	// Worst case: Theta(1)
	// Total complexity: Theta(1)
	//TODO - Implementation
	return currentPosition < bag.positionsSize;
}



TElem BagIterator::getCurrent() const
{
	// Best case: Theta(1)
	// Worst case: Theta(1)
	// Total complexity: Theta(1)
	//TODO - Implementation
	if (!valid()) {
		throw exception();
	}
	return bag.uniqueElements[bag.positions[currentPosition]];
}
