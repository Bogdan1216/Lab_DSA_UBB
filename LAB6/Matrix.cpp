#include "Matrix.h"
#include <exception>
using namespace std;

// Best case: Theta(1)
// Worst case: Theta(1)
// Total complexity: Theta(1)
bool Matrix::validPosition(int i, int j) const {
	return i >= 0 && i < this->lines && j >= 0 && j < this->columns;
}

// Best case: Theta(1)
// Worst case: Theta(1)
// Total complexity: Theta(1)
// decide if we go left or right in bst (-1 left) (1 right)( 0 found)
int Matrix::comparePosition(int line1, int column1, int line2, int column2) const {
	if (line1 < line2) {
		return -1;
	}
	if (line1 > line2) {
		return 1;
	}
	if (column1 < column2) {
		return -1;
	}
	if (column1 > column2) {
		return 1;
	}
	return 0;
}


// Best case: Theta(1)
// Worst case: Theta(1)
// Total complexity: Theta(1)
Matrix::Matrix(int nrLines, int nrCols) {
	   
	//TODO - Implementation
	if (nrLines <= 0 || nrCols <= 0) {
		throw exception();
	}

	this->lines = nrLines;
	this->columns = nrCols;
	this->root = nullptr;
}

// Best case: Theta(1)
// Worst case: Theta(1)
// Total complexity: Theta(1)
int Matrix::nrLines() const {
	//TODO - Implementation
	return this->lines;
}

// Best case: Theta(1)
// Worst case: Theta(1)
// Total complexity: Theta(1)
int Matrix::nrColumns() const {
	//TODO - Implementation
	return this->columns;
}


// Best case: Theta(1) - the position is in the root or the BST is empty
// Worst case: Theta(h) - we search on a path of height h
// Total complexity: O(h), where h is the height of the BST
TElem Matrix::element(int i, int j) const {
	//TODO - Implementation
	if (!this->validPosition(i, j)) {
		throw exception();
	}

	Node* current = this->root;

	while (current != nullptr) {
		int comparison = this->comparePosition(i, j, current->line, current->column);

		if (comparison == 0) {
			return current->value;
		}

		if (comparison < 0) {
			current = current->left;
		}
		else {
			current = current->right;
		}
	}

	return NULL_TELEM;
}



// Best case: Theta(1) - the position is in the root or we insert in an empty BST
// Worst case: Theta(h) - we go on a path of height h
// Total complexity: O(h), where h is the height of the BST
TElem Matrix::modify(int i, int j, TElem e) {
	//TODO - Implementation
	if (!this->validPosition(i, j)) {
		throw exception();
	}

	Node* current = this->root;
	Node* parent = nullptr;

	while (current != nullptr) {
		int comparison = this->comparePosition(i, j, current->line, current->column);

		if (comparison == 0) {
			TElem oldValue = current->value;

			if (e != NULL_TELEM) {
				current->value = e;
				return oldValue;
			}

			if (current->left == nullptr || current->right == nullptr) {
				Node* child;

				if (current->left != nullptr) {
					child = current->left;
				}
				else {
					child = current->right;
				}

				if (parent == nullptr) {
					this->root = child;
				}
				else if (parent->left == current) {
					parent->left = child;
				}
				else {
					parent->right = child;
				}

				delete current;
			}
			else {
				Node* successorParent = current;
				Node* successor = current->right;

				while (successor->left != nullptr) {
					successorParent = successor;
					successor = successor->left;
				}

				current->line = successor->line;
				current->column = successor->column;
				current->value = successor->value;

				Node* successorChild = successor->right;

				if (successorParent->left == successor) {
					successorParent->left = successorChild;
				}
				else {
					successorParent->right = successorChild;
				}

				delete successor;
			}

			return oldValue;
		}

		parent = current;

		if (comparison < 0) {
			current = current->left;
		}
		else {
			current = current->right;
		}
	}

	if (e == NULL_TELEM) {
		return NULL_TELEM;
	}

	Node* newNode = new Node;
	newNode->line = i;
	newNode->column = j;
	newNode->value = e;
	newNode->left = nullptr;
	newNode->right = nullptr;

	if (parent == nullptr) {
		this->root = newNode;
	}
	else if (this->comparePosition(i, j, parent->line, parent->column) < 0) {
		parent->left = newNode;
	}
	else {
		parent->right = newNode;
	}

	return NULL_TELEM;
}

// Best case: Theta(1) - the subtree is empty
// Worst case: Theta(n) - all nodes from the subtree are deleted
// Total complexity: O(n), where n is the number of nodes from the subtree
void Matrix::destroy(Node* node) {
	if (node != nullptr) {
		this->destroy(node->left);
		this->destroy(node->right);
		delete node;
	}
}


// Best case: Theta(1) - the matrix has no non-zero elements
// Worst case: Theta(n) - all non-zero elements are deleted
// Total complexity: O(n)
Matrix::~Matrix() {
	this->destroy(this->root);
}