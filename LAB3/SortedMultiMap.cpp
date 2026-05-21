#include "SMMIterator.h"
#include "SortedMultiMap.h"
#include <iostream>
#include <vector>
#include <exception>
using namespace std;


// Best case: Theta(1)
// Worst case: Theta(1)
// Total complexity: Theta(1)
SortedMultiMap::SortedMultiMap(Relation r) {
	//TODO - Implementation
	head = nullptr;
	numberOfElements = 0;
	relation = r;
}

// Best case: Theta(1) - the new pair is inserted at the beginning
// Worst case: Theta(n) - we traverse all existing pairs
// Total complexity: O(n)
void SortedMultiMap::add(TKey c, TValue v) {
	//TODO - Implementation
	Node* newNode = new Node;
	newNode->info = make_pair(c, v);
	newNode->next = nullptr;

	if (head == nullptr || !relation(head->info.first, c)) {
		newNode->next = head;
		head = newNode;
	}
	else {
		Node* current = head;

		while (current->next != nullptr && relation(current->next->info.first, c)) {
			current = current->next;
		}

		newNode->next = current->next;
		current->next = newNode;
	}

	numberOfElements++;
}

// Best case: Theta(1) - - the map is empty or the searched key is before the first useful key
// Worst case: Theta(n) - the searched key is near the end or all nodes must be checked
// Total complexity: O(n)
vector<TValue> SortedMultiMap::search(TKey c) const {
	//TODO - Implementation
	vector<TValue> values;
	Node* current = head;

	while (current != nullptr && relation(current->info.first, c)) {
		if (current->info.first == c) {
			values.push_back(current->info.second);
		}

		current = current->next;
	}

	return values;
}


// Best case: Theta(1) - the pair is in the first node
// Worst case: Theta(n) - the pair is missing or is in the last node
// Total complexity: O(n)
bool SortedMultiMap::remove(TKey c, TValue v) {
	//TODO - Implementation
	if (head == nullptr) {
		return false;
	}

	if (head->info.first == c && head->info.second == v) {
		Node* nodeToDelete = head;
		head = head->next;
		delete nodeToDelete;
		numberOfElements--;
		return true;
	}

	Node* previous = head;
	Node* current = head->next;

	while (current != nullptr) {
		if (current->info.first == c && current->info.second == v) {
			previous->next = current->next;
			delete current;
			numberOfElements--;
			return true;
		}

		previous = current;
		current = current->next;
	}

	return false;
}


// Best case: Theta(1)
// Worst case: Theta(1)
// Total complexity: Theta(1)
int SortedMultiMap::size() const {
	//TODO - Implementation
	return numberOfElements;
}

// Best case: Theta(1)
// Worst case: Theta(1)
// Total complexity: Theta(1)
bool SortedMultiMap::isEmpty() const {
	//TODO - Implementation
	return numberOfElements == 0;
}


// Best case: Theta(1)
// Worst case: Theta(1)
// Total complexity: Theta(1)
SMMIterator SortedMultiMap::iterator() const {
	return SMMIterator(*this);
}

// Best case: Theta(1) - the map is empty
// Worst case: Theta(n) - all nodes must be deleted
// Total complexity:O(n)
SortedMultiMap::~SortedMultiMap() {
	//TODO - Implementation
	Node* current = head;

	while (current != nullptr) {
		Node* nodeToDelete = current;
		current = current->next;
		delete nodeToDelete;
	}
}
