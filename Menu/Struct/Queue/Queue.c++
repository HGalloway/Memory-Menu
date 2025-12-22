#include "Queue.h"

std::string* Queue::newArray(int size) {
    return new std::string[size];
}

void Queue::resize(int newSize) {
    std::string* copyArray = newArray(newSize);
    delete[] queueArray;
    queueArray = copyArray;
    maxSize = newSize - 1;
}

void Queue::resetCounts() {
    currentCount = 0;
    front = 0;
} 

Queue::Queue(int queueSize) { // I think there may be an issue with mem management here
    maxSize = queueSize - 1;
    resetCounts();
    queueArray = newArray(queueSize);
}

void Queue::push(std::string value) {
    try {
        if (currentCount <= maxSize) {
            //(queueArray + currentCount)
            queueArray[currentCount].assign(value);
            currentCount++;
        }
        else {
            //char currentPlace = static_cast<char>(currentCount);
            throw std::length_error("queue out of space");
        }
    }
    catch (std::out_of_range rangeError) {
        throw rangeError;
    }
}

std::string* Queue::pop() {
    poppedString = *(queueArray + front);
    (queueArray + front)->clear();
    front++;
    currentCount--;
    return &poppedString;
}

//std::string* Queue::get() {
//    try {
//        return queueArray;
//    }
//    catch (std::exception getExcept) {
//        throw getExcept;
//    }
//}

std::string* Queue::get(int index) {
    try {
        return (queueArray + index);
    }
    catch (std::exception getExcept) {
        throw getExcept;
    }
}

int Queue::getSize() {
    return maxSize;
}

int Queue::getCount() {
    return currentCount;
}

void Queue::extend(int totalSize) {
    resize(totalSize);
}

void Queue::clear() {
    for (int i = 0; i <= currentCount; ++i) {
        *(queueArray + i) = "";
    }
    resetCounts();
}

bool Queue::isFull() {
    if (currentCount == maxSize) {
        return true;
    }
    return false;
}

bool Queue::isEmpty() {
    if (currentCount == 0) {
        return true;
    }
    return false;
}

Queue::~Queue() {
    delete[] queueArray;
}