#include <exception>
#include "FixedCapBiMap.h"
#include "FixedCapBiMapIterator.h"

FixedCapBiMap::FixedCapBiMap(int capacity) {
    //Constructor

    if (capacity <= 0) {
        throw std::exception("Invalid capacity");
    }
    this->capacity = capacity;
    this->mapSize = 0;
    this->elements = new TElem[this->capacity];
}

FixedCapBiMap::~FixedCapBiMap() {
    //Destructor

    delete[] this->elements;
}

bool FixedCapBiMap::add(TKey c, TValue v){
    //Add O(n)

    if (isFull()) {
        throw std::exception();
    }

    int occurrences = 0;

    for (int i = 0; i < mapSize; i++)
        if (elements[i].first == c)
            occurrences++;

    if (occurrences >= 2)
        return false;

    elements[mapSize] = TElem(c, v);
    mapSize++;
    return true;
}

ValuePair FixedCapBiMap::search(TKey c) const{
    //Search  O(n)

    TValue first = NULL_TVALUE, second = NULL_TVALUE;

    for (int i = 0; i < mapSize; i++)
        if (elements[i].first == c) {
            if (first == NULL_TVALUE)
                first = elements[i].second;
            else
                second = elements[i].second;
        }

    return ValuePair(first, second);
}

bool FixedCapBiMap::remove(TKey c, TValue v){
    //Remove  O(n)

    for(int i = 0; i < mapSize; i++)
        if (elements[i].first == c && elements[i].second == v) {
            elements[i] = elements[mapSize - 1];
            mapSize--;
            return true;
        }

    return false;
}


int FixedCapBiMap::size() const {
    //Size O(1)

    return this->mapSize;
}

bool FixedCapBiMap::isEmpty() const{
    //IsEmpty O(1)

    return this->mapSize == 0;
}

bool FixedCapBiMap::isFull() const {
    //IsFull O(1)

    return this->mapSize == capacity;
}

FixedCapBiMapIterator FixedCapBiMap::iterator() const {
    //Iterator O(1)

    return FixedCapBiMapIterator(*this);
}



