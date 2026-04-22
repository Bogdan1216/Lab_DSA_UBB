#include "SMMIterator.h"
#include "SortedMultiMap.h"

// Best case: Theta(1)
// Worst case: Theta(1)
// Total complexity: Theta(1)
SMMIterator::SMMIterator(const SortedMultiMap& d) : map(d){
	//TODO - Implementation
	currentNode = map.head;
}

// Best case: Theta(1)
// Worst case: Theta(1)
// Total complexity: Theta(1)
void SMMIterator::first(){
	//TODO - Implementation
	currentNode = map.head;
}

// Best case: Theta(1)
// Worst case: Theta(1)
// Total complexity: Theta(1)
void SMMIterator::next(){
	//TODO - Implementation
	if (!valid()) {
		throw std::exception();
	}

	currentNode = currentNode->next;
}

// Best case: Theta(1)
// Worst case: Theta(1)
// Total complexity: Theta(1)
bool SMMIterator::valid() const{
	//TODO - Implementation
	return currentNode != nullptr;
}

// Best case: Theta(1)
// Worst case: Theta(1)
// Total complexity: Theta(1)
TElem SMMIterator::getCurrent() const{
	//TODO - Implementation
	if (!valid()) {
		throw std::exception();
	}

	return currentNode->info;
}


