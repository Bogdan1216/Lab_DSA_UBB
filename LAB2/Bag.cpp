#include "Bag.h"
#include "BagIterator.h"
#include <exception>
#include <iostream>
using namespace std;


Bag::Bag() {
	//Complexity
	// Best case: Theta(1)
	// Worst case: Theta(1)
	// Total complexity: )(1)
	//TODO - Implementation
	uniqueCapacity = 10;
	positionsCapacity = 10;

	uniqueSize = 0;
	positionsSize = 0;

	uniqueElements = new TElem[uniqueCapacity];
	positions = new int[positionsCapacity];

}


void Bag::add(TElem elem) {
	//Complexity
	// Best case: Theta(1)
	// Worst case: Theta(uniqueSize + positionsSize)
	// Total complexity: Theta(uniqueSize + positionsSize)
	//TODO - Implementation
	int positionInUnique = -1;

	for (int i = 0; i < uniqueSize; i++) {
		if (uniqueElements[i] == elem) {
			positionInUnique = i;
			break;
		}
	}

	if (positionInUnique == -1) {
		if (uniqueSize == uniqueCapacity) {
			uniqueCapacity *= 2;
			TElem* newUniqueElements = new TElem[uniqueCapacity];
			for (int i = 0; i < uniqueSize; i++) {
				newUniqueElements[i] = uniqueElements[i];
			}
			delete[] uniqueElements;
			uniqueElements = newUniqueElements;
		}

		uniqueElements[uniqueSize] = elem;
		positionInUnique = uniqueSize;
		uniqueSize++;
	}

	if (positionsSize == positionsCapacity) {
		positionsCapacity *= 2;
		int* newPositions = new int[positionsCapacity];
		for (int i = 0; i < positionsSize; i++) {
			newPositions[i] = positions[i];
		}
		delete[] positions;
		positions = newPositions;
	}

	positions[positionsSize] = positionInUnique;
	positionsSize++;
}


bool Bag::remove(TElem elem) {
	//Complexity
	// Best case: Theta(1)
	// Worst case: Theta(uniqueSize + positionsSize)
	// Total complexity: Theta(uniqueSize + positionsSize)
	//TODO - Implementation
	int positionInUnique = -1;

	for (int i = 0; i < uniqueSize; i++) {
		if (uniqueElements[i] == elem) {
			positionInUnique = i;
			break;
		}
	}

	if (positionInUnique == -1) {
		return false;
	}

	int positionInPositions = -1;
	for (int i = 0; i < positionsSize; i++) {
		if (positions[i] == positionInUnique) {
			positionInPositions = i;
			break;
		}
	}

	if (positionInPositions == -1) {
		return false;
	}

	positions[positionInPositions] = positions[positionsSize - 1];
	positionsSize--;

	bool stillAppears = false;
	for (int i = 0; i < positionsSize; i++) {
		if (positions[i] == positionInUnique) {
			stillAppears = true;
			break;
		}
	}

	if (!stillAppears) {
		int lastUniquePosition = uniqueSize - 1;

		if (positionInUnique != lastUniquePosition) {
			uniqueElements[positionInUnique] = uniqueElements[lastUniquePosition];

			for (int i = 0; i < positionsSize; i++) {
				if (positions[i] == lastUniquePosition) {
					positions[i] = positionInUnique;
				}
			}
		}

		uniqueSize--;
	}

	return true;
}


bool Bag::search(TElem elem) const {
	//Complexity
	// Best case: Theta(1)
	// Worst case: Theta(uniqueSize)
	// Total complexity: Theta(uniqueSize)
	//TODO - Implementation
	for (int i = 0; i < uniqueSize; i++) {
		if (uniqueElements[i] == elem) {
			return true;
		}
	}
	return false;
}

int Bag::nrOccurrences(TElem elem) const {
	// Best case: Theta(1)
	// Worst case: Theta(uniqueSize + positionsSize)
	// Total complexity: Theta(uniqueSize + positionsSize)
	//TODO - Implementation
	int positionInUnique = -1;

	for (int i = 0; i < uniqueSize; i++) {
		if (uniqueElements[i] == elem) {
			positionInUnique = i;
			break;
		}
	}

	if (positionInUnique == -1) {
		return 0;
	}

	int count = 0;
	for (int i = 0; i < positionsSize; i++) {
		if (positions[i] == positionInUnique) {
			count++;
		}
	}

	return count;
}


int Bag::size() const {
	//Complexity
	// Best case: Theta(1)
	// Worst case: Theta(1)
	// Total complexity: Theta(1)
	//TODO - Implementation
	return positionsSize;
}


bool Bag::isEmpty() const {
	//Complexity
	// Best case: Theta(1)
	// Worst case: Theta(1)
	// Total complexity: Theta(1)
	//TODO - Implementation
	return positionsSize == 0;
}

BagIterator Bag::iterator() const {
	// Best case: Theta(1)
	// Worst case: Theta(1)
	// Total complexity: Theta(1)
	return BagIterator(*this);
}


Bag::~Bag() {
	// Best case: Theta(1)
	// Worst case: Theta(1)
	// Total complexity: Theta(1)
	//TODO - Implementation
	delete[] uniqueElements;
	delete[] positions;
}

