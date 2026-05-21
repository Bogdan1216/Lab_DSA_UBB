#include <exception>
#include "ListIterator.h"
#include "IteratedList.h"

IteratedList::IteratedList() {
	//TODO - Implementation
	// Best case: Theta(capacity)
	// Worst case: Theta(capacity)
	// Total complexity: O(capacity)
	this->capacity = 10;
	this->elems = new TElem[this->capacity];
	this->next = new int[this->capacity];
	this->head = -1;
	this->tail = -1;
	this->firstEmpty = 0;
	this->listSize = 0;

	for (int i = 0; i < this->capacity - 1; i++) {
		this->next[i] = i + 1;
	}
	this->next[this->capacity - 1] = -1;
}


void IteratedList::resize() {
	// Best case: Theta(capacity)
	// Worst case: Theta(capacity)
	// Total complexity: O(capacity)
	int oldCapacity = this->capacity;
	int newCapacity = this->capacity * 2;

	TElem* newElems = new TElem[newCapacity];
	int* newNext = new int[newCapacity];

	for (int i = 0; i < oldCapacity; i++) {
		newElems[i] = this->elems[i];
		newNext[i] = this->next[i];
	}

	for (int i = oldCapacity; i < newCapacity - 1; i++) {
		newNext[i] = i + 1;
	}
	newNext[newCapacity - 1] = -1;

	delete[] this->elems;
	delete[] this->next;

	this->elems = newElems;
	this->next = newNext;
	this->firstEmpty = oldCapacity;
	this->capacity = newCapacity;
}

int IteratedList::allocatePosition() {
	// Best case: Theta(1)
	// Worst case: Theta(capacity) - resize is needed
	// Total complexity: O(capacity)
	if (this->firstEmpty == -1) {
		this->resize();
	}

	int allocatedPosition = this->firstEmpty;
	this->firstEmpty = this->next[allocatedPosition];
	this->next[allocatedPosition] = -1;
	return allocatedPosition;
}

void IteratedList::freePosition(int position) {
	// Best case: Theta(1)
	// Worst case: Theta(1)
	// Total complexity: O(1)
	this->next[position] = this->firstEmpty;
	this->firstEmpty = position;
}

int IteratedList::size() const {
	//TODO - Implementation
	// Best case: Theta(1)
	// Worst case: Theta(1)
	// Total complexity: O(1)
	return this->listSize;
}

bool IteratedList::isEmpty() const {
	//TODO -  Implementation
	// Best case: Theta(1)
	// Worst case: Theta(1)
	// Total complexity: O(1)
	return this->listSize == 0;
}

ListIterator IteratedList::first() const {
	// Best case: Theta(1)
	// Worst case: Theta(1)
	// Total complexity: O(1)
	return ListIterator(*this);
}

TElem IteratedList::getElement(ListIterator pos) const {
	//TODO - Implementation
	// Best case: Theta(1)
	// Worst case: Theta(1)
	// Total complexity: O(1)
	if (&pos.list != this || !pos.valid()) {
		throw std::exception();
	}
	return this->elems[pos.currentPosition];
}

TElem IteratedList::remove(ListIterator& pos) {
	//TODO - Implementation
	// Best case: Theta(1) - the removed element is the head
	// Worst case: Theta(n) - the previous node must be found
	// Total complexity: O(n)
	if (&pos.list != this || !pos.valid()) {
		throw std::exception();
	}

	int removedPosition = pos.currentPosition;
	int nextPosition = this->next[removedPosition];
	TElem removedElement = this->elems[removedPosition];

	if (removedPosition == this->head) {
		this->head = nextPosition;
		if (removedPosition == this->tail) {
			this->tail = nextPosition;
		}
	}
	else {
		int previousPosition = this->head;
		while (previousPosition != -1 && this->next[previousPosition] != removedPosition) {
			previousPosition = this->next[previousPosition];
		}

		this->next[previousPosition] = nextPosition;
		if (removedPosition == this->tail) {
			this->tail = previousPosition;
		}
	}

	this->freePosition(removedPosition);
	this->listSize--;
	if (this->listSize == 0) {
		this->head = -1;
		this->tail = -1;
	}

	pos.currentPosition = nextPosition;
	return removedElement;
}


ListIterator IteratedList::search(TElem e) const{
	//TODO - Implementation
	// Best case: Theta(1) - the element is stored in the first node
	// Worst case: Theta(n) - the element is last or does not exist
	// Total complexity: Theta(n)
	ListIterator iterator(*this);
	while (iterator.valid() && iterator.getCurrent() != e) {
		iterator.next();
	}
	return iterator;
}

TElem IteratedList::setElement(ListIterator pos, TElem e) {
    //TODO - Implementation
	// Best case: Theta(1)
	// Worst case: Theta(1)
	// Total complexity: Theta(1)
	if (&pos.list != this || !pos.valid()) {
		throw std::exception();
	}

	TElem oldElement = this->elems[pos.currentPosition];
	this->elems[pos.currentPosition] = e;
	return oldElement;
}

void IteratedList::addToPosition(ListIterator& pos, TElem e) {
    //TODO - Implementation
	// Best case: Theta(1)
	// Worst case: Theta(capacity) - resize is needed
	// Total complexity: Theta(capacity)
	if (&pos.list != this || !pos.valid()) {
		throw std::exception();
	}

	int newPosition = this->allocatePosition();
	this->elems[newPosition] = e;
	this->next[newPosition] = this->next[pos.currentPosition];
	this->next[pos.currentPosition] = newPosition;

	if (pos.currentPosition == this->tail) {
		this->tail = newPosition;
	}

	this->listSize++;
	pos.currentPosition = newPosition;
}

void IteratedList::addToBeginning(TElem e) {
	//TODO - Implementation
	// Best case: Theta(1)
	// Worst case: Theta(capacity) - resize is needed
	// Total complexity: Theta(capacity)
	int newPosition = this->allocatePosition();
	this->elems[newPosition] = e;
	this->next[newPosition] = this->head;
	this->head = newPosition;

	if (this->tail == -1) {
		this->tail = newPosition;
	}

	this->listSize++;
}

void IteratedList::addToEnd(TElem e) {
	//TODO - Implementation
	// Best case: Theta(1)
	// Worst case: Theta(capacity) - resize is needed
	// Total complexity: O(capacity)
	int newPosition = this->allocatePosition();
	this->elems[newPosition] = e;
	this->next[newPosition] = -1;

	if (this->head == -1) {
		this->head = newPosition;
		this->tail = newPosition;
	}
	else {
		this->next[this->tail] = newPosition;
		this->tail = newPosition;
	}

	this->listSize++;
}

IteratedList::~IteratedList() {
	//TODO - Implementation
	// Best case: Theta(1)
	// Worst case: Theta(1)
	// Total complexity: Theta(1)
	delete[] this->elems;
	delete[] this->next;
}
