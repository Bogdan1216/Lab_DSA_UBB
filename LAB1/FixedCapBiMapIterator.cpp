#include "FixedCapBiMap.h"
#include "FixedCapBiMapIterator.h"
#include <exception>
using namespace std;


FixedCapBiMapIterator::FixedCapBiMapIterator(const FixedCapBiMap& d) : map(d)
{
    //Constructor

    current = 0;
}


void FixedCapBiMapIterator::first() {
    //First element

    current = 0;
}


void FixedCapBiMapIterator::next() {
    //Next element

    if (!valid())
        throw exception();
    current++;
}


TElem FixedCapBiMapIterator::getCurrent(){
    //Return current element

    if (!valid())
        throw exception();
    return map.elements[current];
}


bool FixedCapBiMapIterator::valid() const {
    //Validate an element

    return current < map.mapSize;
}



