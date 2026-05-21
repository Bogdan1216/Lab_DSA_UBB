#include "Map.h"
#include "MapIterator.h"

// Best case: Theta(1)
// Worst case: Theta(1)
// Total complexity: Theta(1)
int Map::hashFunction(TKey key) const {
	int position = key % this->capacity;

	if (position < 0) {
		position = position + this->capacity;
	}

	return position;
}


// Best case: Theta(1) - the number is smaller than 2 or divisible by 2
// Worst case: Theta(sqrt(number)) - possible divisors are checked up to sqrt(number)
// Total complexity: O(sqrt(number))
bool Map::isPrime(int number) const {
	if (number < 2) {
		return false;
	}

	if (number == 2) {
		return true;
	}

	if (number % 2 == 0) {
		return false;
	}

	for (int divisor = 3; divisor * divisor <= number; divisor += 2) {
		if (number % divisor == 0) {
			return false;
		}
	}

	return true;
}


// Best case: Theta(sqrt(number)) - the number is already prime
// Worst case: O(k * sqrt(number + k)) - k numbers are tested until the next prime is found
// Total complexity: O(k * sqrt(number + k))
int Map::nextPrime(int number) const {
	while (!this->isPrime(number)) {
		number++;
	}

	return number;
}
// Best case: Theta(capacity) - all elements are reinserted without collisions
// Worst case: Theta(capacity * newCapacity) - many collisions appear during rehashing
// Total complexity: O(capacity * newCapacity)
void Map::resizeAndRehash() {
	int oldCapacity = this->capacity;
	TElem* oldElements = this->elements;
	int* oldStates = this->states;

	this->capacity = this->nextPrime(2 * this->capacity + 1);
	this->elements = new TElem[this->capacity];
	this->states = new int[this->capacity];

	for (int i = 0; i < this->capacity; i++) {
		this->states[i] = EMPTY;
	}

	int oldNumberOfPairs = this->numberOfPairs;
	this->numberOfPairs = 0;

	for (int i = 0; i < oldCapacity; i++) {
		if (oldStates[i] == OCCUPIED) {
			this->add(oldElements[i].first, oldElements[i].second);
		}
	}

	this->numberOfPairs = oldNumberOfPairs;

	delete[] oldElements;
	delete[] oldStates;
}


// Best case: Theta(capacity) - all states are initialized
// Worst case: Theta(capacity) - all states are initialized
// Total complexity: Theta(capacity)
Map::Map() {
	//TODO - Implementation
	this->capacity = 17;
	this->numberOfPairs = 0;

	this->elements = new TElem[this->capacity];
	this->states = new int[this->capacity];

	for (int i = 0; i < this->capacity; i++) {
		this->states[i] = EMPTY;
	}
}




// Best case: Theta(1)
// Worst case: Theta(capacity)
// Total complexity: O(capacity)
Map::~Map() {
	//TODO - Implementation
	delete[] this->elements;
	delete[] this->states;
}




// Best case: Theta(1) - the key is found or inserted on the first probed position
// Worst case: Theta(capacity) without resize, Theta(capacity * newCapacity) with resize
// Total complexity: O(capacity * newCapacity), amortized O(1) when there are few collisions
TValue Map::add(TKey c, TValue v){
	//TODO - Implementation
	if ((double)(this->numberOfPairs + 1) / this->capacity > this->maximumLoadFactor) {
		this->resizeAndRehash();
	}

	int hashPosition = this->hashFunction(c);
	int firstDeletedPosition = -1;

	for (int i = 0; i < this->capacity; i++) {
		int position = (hashPosition + i * i) % this->capacity;

		if (this->states[position] == OCCUPIED && this->elements[position].first == c) {
			TValue oldValue = this->elements[position].second;
			this->elements[position].second = v;
			return oldValue;
		}

		if (this->states[position] == DELETED && firstDeletedPosition == -1) {
			firstDeletedPosition = position;
		}

		if (this->states[position] == EMPTY) {
			if (firstDeletedPosition != -1) {
				position = firstDeletedPosition;
			}

			this->elements[position] = TElem(c, v);
			this->states[position] = OCCUPIED;
			this->numberOfPairs++;

			return NULL_TVALUE;
		}
	}

	if (firstDeletedPosition != -1) {
		this->elements[firstDeletedPosition] = TElem(c, v);
		this->states[firstDeletedPosition] = OCCUPIED;
		this->numberOfPairs++;

		return NULL_TVALUE;
	}

	this->resizeAndRehash();
	return this->add(c, v);
}


// Best case: Theta(1) - the key is on the first probed position or that position is empty
// Worst case: Theta(capacity) - the probing sequence must be fully checked
// Total complexity: O(capacity)
TValue Map::search(TKey c) const{
	//TODO - Implementation
	int hashPosition = this->hashFunction(c);

	for (int i = 0; i < this->capacity; i++) {
		int position = (hashPosition + i * i) % this->capacity;

		if (this->states[position] == EMPTY) {
			return NULL_TVALUE;
		}

		if (this->states[position] == OCCUPIED && this->elements[position].first == c) {
			return this->elements[position].second;
		}
	}

	return NULL_TVALUE;
}


// Best case: Theta(1) - the key is on the first probed position or that position is empty
// Worst case: Theta(capacity) - the probing sequence must be fully checked
// Total complexity: O(capacity)
TValue Map::remove(TKey c){
	//TODO - Implementation
	int hashPosition = this->hashFunction(c);

	for (int i = 0; i < this->capacity; i++) {
		int position = (hashPosition + i * i) % this->capacity;

		if (this->states[position] == EMPTY) {
			return NULL_TVALUE;
		}

		if (this->states[position] == OCCUPIED && this->elements[position].first == c) {
			TValue oldValue = this->elements[position].second;
			this->states[position] = DELETED;
			this->numberOfPairs--;

			return oldValue;
		}
	}

	return NULL_TVALUE;
}


// Best case: Theta(1)
// Worst case: Theta(1)
// Total complexity: Theta(1)
int Map::size() const {
	//TODO - Implementation
	return this->numberOfPairs;
}


// Best case: Theta(1)
// Worst case: Theta(1)
// Total complexity: Theta(1)
bool Map::isEmpty() const{
	//TODO - Implementation
	return this->numberOfPairs == 0;
}

MapIterator Map::iterator() const {
	return MapIterator(*this);
}	



