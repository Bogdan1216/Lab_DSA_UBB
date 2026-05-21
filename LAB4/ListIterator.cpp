#include "ListIterator.h"
#include "IteratedList.h"
#include <exception>

ListIterator::ListIterator(const IteratedList& list) : list(list) {
	//TODO - Implementation
	// Best case: Theta(1)
	// Worst case: Theta(1)
	// Total complexity: Theta(1)
	this->currentPosition = this->list.head;
}

void ListIterator::first() {
	//TODO - Implementation
	// Best case: Theta(1)
	// Worst case: Theta(1)
	// Total complexity: Theta(1)
	this->currentPosition = this->list.head;
}

void ListIterator::next() {
	//TODO - Implementation
	// Best case: Theta(1)
	// Worst case: Theta(1)
	// Total complexity: Theta(1)
	if (!this->valid()) {
		throw std::exception();
	}
	this->currentPosition = this->list.next[this->currentPosition];
}

bool ListIterator::valid() const {
	//TODO - Implementation
	// Best case: Theta(1)
	// Worst case: Theta(1)
	// Total complexity: Theta(1)
	return this->currentPosition != -1;
}

TElem ListIterator::getCurrent() const {
	//TODO - Implementation
	// Best case: Theta(1)
	// Worst case: Theta(1)
	// Total complexity: Theta(1)
	if (!this->valid()) {
		throw std::exception();
	}
	return this->list.elems[this->currentPosition];
}



