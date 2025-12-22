#include "ArrayList.h"

// Array Functions
// TODO?: empty strings in array should be nullptr
void ArrayList::setArray(std::string* arrayPtr) {
    userArray = arrayPtr;
}

std::string* ArrayList::createArray(int size) {
    return new std::string[size];
}

void ArrayList::copyArray(std::string* copyArray) {
    for (int i = 0; i <= arraySize-1; i++) {
        *(copyArray + i) = *(userArray + i);
    }
}

//clearArray function that takes no params and clears the entire thing. 

void ArrayList::clearArray(std::string* arrayPtr, Range rangeToClear) {
    int start = rangeToClear.getStart(), end = rangeToClear.getEnd();
    for (int i = start; i <= end - 1; i++) {
        *(arrayPtr + i) = emptyIndexString;
    }
}

void ArrayList::deleteArray(std::string* arrayPtr) {
    delete[] arrayPtr;
}

// Size/Memory Functions

void ArrayList::setArraySize(int newSize) {
    arraySize = newSize;
}

void ArrayList::allocateMoreMem(int newSize) {
    std::string* newArray = createArray(newSize);

    copyArray(newArray);

    clearArray(newArray, Range(arraySize, newSize));

    deleteArray(userArray);
    	
    setArray(newArray);
    setArraySize(newSize);
}

void ArrayList::checkMem() {
    if ((arraySize - 1) == elementCount) { 
        throw std::length_error("ArrayList out of space!");
    }
}

// Index Functions

void ArrayList::setIndex(int index, std::string value) {
    if (value != emptyIndexString) {
        checkMem();
    }
    
    userArray[index] = value;
}

void ArrayList::resetElementCount() {
    elementCount = 0;
}

void ArrayList::setElementCount(bool increment) {
    if (increment == true) {
        elementCount = elementCount + 1;
    }
    else {
        elementCount = elementCount - 1;
    }
}

std::string ArrayList::getIndex(int index) {
    return *(userArray + index);
}

int ArrayList::findEmptyIndex() {
    for (int i = 0; i < arraySize-1; i++) {
        if (*(userArray + i) == emptyIndexString) {
            return i;
        }
    }
    throw std::length_error("ArrayList out of space");
}

// Public Functions

//Perhaps a strict bool? : True = ordered, do not wrap, create new sector and link; False = Wrap; 
ArrayList::ArrayList(int size) {
    setArray(nullptr);

    setArraySize(size);
    resetElementCount();

    setArray(createArray(arraySize));
    clearArray(userArray, Range(0, arraySize));
}

std::string ArrayList::getElement(int index) {
    return getIndex(index);
}

int ArrayList::getArraySize() {
    return arraySize;
}

int ArrayList::getElementCount() {
    return elementCount;
}

void ArrayList::insertElement(int index, std::string value) {
    if (!(index > arraySize)) {
        // Maybe checkMem here? 
        setIndex(index, value); //Keeps this single function
        setElementCount(true);
    }
}

int ArrayList::addElement(std::string value) {
    int index = findEmptyIndex();
    insertElement(index, value);
    return index;
}

void ArrayList::addIndecies(int numOfIndecies) {
    allocateMoreMem(arraySize + numOfIndecies);
}

int ArrayList::findEmpty() {
    return findEmptyIndex();
}

void ArrayList::deleteElement(int index) {
    setIndex(index, emptyIndexString);
    setElementCount(false);
}

void ArrayList::clearElements(Range rangeToClear) {
    clearArray(userArray, rangeToClear);
}

ArrayList::~ArrayList() {
    deleteArray(userArray);
}