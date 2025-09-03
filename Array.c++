#include "Array.h"

Array* Array::instance = nullptr;

Array::Array() {
    setArrayInstance(nullptr);

    arraySize = 5;
    sizeMod = 5;
    emptyIndicesLeft = arraySize;
    greatestIndexAccessed = 0;
    emptyIndexString = " "; //"\"\"";

    setArrayInstance(createArray(arraySize));
    clearArray(userArray, createRange(greatestIndexAccessed, arraySize));
}

// Array Functions

void Array::setArrayInstance(std::string* arrayPtr) {
    userArray = arrayPtr;
}

std::string* Array::getArrayInstance() {
    return userArray;
}

std::string* Array::createArray(int size) {
    return new std::string[size];
}

void Array::copyArray(std::string* arrayPtr) {
    for (int i = 0; i <= arraySize-1; i++) {
        *(arrayPtr + i) = *(userArray + i);
    }
}

void Array::clearArray(std::string* arrayPtr, int* range) {
    for (int i = *(range + 0); i <= *(range + 1) - 1; i++) {
        *(arrayPtr + i) = emptyIndexString;
    }
    delete range;
}

void Array::deleteArray(std::string* arrayPtr) {
    delete[] arrayPtr;
}

// Size/Memory Functions

void Array::setArraySize(int newSize) {
    emptyIndicesLeft = (newSize - arraySize) + emptyIndicesLeft;
    arraySize = newSize;
}

bool Array::isArrayFull() {
    for (int i = greatestIndexAccessed; i < arraySize - 1; ++i) {
        if (*(userArray + i) == emptyIndexString) {
            return false;
        }
    }
    for (int i = greatestIndexAccessed; i > 0; --i) {
        if (*(userArray + i) == emptyIndexString) {
            return false;
        }
    }
    return true;
}

void Array::allocateMoreMem(int newSize) {
    std::string* newArray = createArray(newSize);

    copyArray(newArray);

    clearArray(newArray, createRange(arraySize, newSize));

    deleteArray(userArray);
    	
    setArrayInstance(newArray);
    setArraySize(newSize);
}

void Array::checkMem() {
    if (emptyIndicesLeft < 1 || isArrayFull() == true) {
        allocateMoreMem(arraySize + sizeMod);
    }
}

// Index Functions

void Array::setIndex(int index, std::string value) {
    checkMem();

    if (*(userArray + index) == emptyIndexString) { 
        --emptyIndicesLeft;
    } 
    else if (index > greatestIndexAccessed) {
        setIndexAccessed(index);
    }

    userArray[index] = value;
}

void Array::setIndexAccessed(int index) {
    greatestIndexAccessed = index;
}

std::string Array::getIndex(int index) {
    return *(userArray + index);
}

int Array::findEmptyIndex() {
    for (int i = greatestIndexAccessed; i < arraySize-1; i++) {
        if (*(userArray + i) == emptyIndexString) {
            return i;
        }
    }
    allocateMoreMem(arraySize + sizeMod);
    return (arraySize - sizeMod) + 1;
}

// Public Functions

void* Array::getInstance() {
    if (instance == nullptr) { // use Array:: on instance if something goes wrong with this.
        instance = new Array();
    }
    return instance;
}

std::string* Array::getArrayCopy() {
    std::string* newArray = new std::string[arraySize];
    copyArray(newArray);
    return newArray;
}

std::string Array::getElement(int index) {
    return getIndex(index);
}

int Array::getArraySize() {
    return arraySize;
}

void Array::addElement(std::string value) {
    setIndex(findEmptyIndex(), value);
}

void Array::insertElement(int index, std::string value) {
    if (!(index > arraySize)) {
        setIndex(index, value);
    }
}

void Array::addIndecies(int numOfIndecies) {
    allocateMoreMem(arraySize + numOfIndecies);
}

int* Array::createRange(int minValue, int maxValue) {
    int* range = new int[2];
    *(range + 0) = minValue;
    *(range + 1) = maxValue;
    return range;
}

void Array::deleteElement(int index) {
    setIndex(index, emptyIndexString);
}

void Array::clearElements(int* range) {
    clearArray(userArray, createRange(*(range + 0), *(range + 1)));
}

Array::~Array() {
    delete[] userArray;
    delete instance;
}