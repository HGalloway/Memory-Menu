#include "Array.h"
#include "Array.c++"

#include <string>
#include <iostream>

using namespace std; 

int main() {
    void* voidPtr = Array::getInstance();
    Array* arrayPtr = static_cast<Array*>(voidPtr);

    arrayPtr->addElement("This time,");
    arrayPtr->insertElement(2, "baby");
    arrayPtr->insertElement(4, "I'll");

    arrayPtr->addIndecies(5);

    arrayPtr->insertElement(5, "be");
    arrayPtr->insertElement(6, "bulletproof");

    arrayPtr->insertElement(8, arrayPtr->getElement(6));

    showArray(arrayPtr);

    arrayPtr->clearElements(arrayPtr->createRange(0,arrayPtr->getArraySize()));

    showArray(arrayPtr);

    return 0;
}

void showArray(Array* arrayPtr) {
    cout << arrayPtr->getArraySize() << endl;
    for (int i = 0; i <= arrayPtr->getArraySize() - 1; i++) {
        cout << i << " | ";
        cout << arrayPtr->getElement(i) << endl;
    }
}