#ifndef ARRAYLIST_H
#define ARRAYLIST_H

#include <string>
#include "Range.h"

#include <memory>

#include <stdexcept>

class ArrayList {
	private: 
        std::string* userArray;

        int arraySize;
        int emptyIndicesLeft;
		int elementCount;
		std::string emptyIndexString = ""; //Change to char | Taking up too much mem relative to it's value as a string.

        // Array Functions
        void setArray(std::string* arrayPtr);

        std::string* createArray(int size);
        void copyArray(std::string* arrayPtr);

        void clearArray(std::string* arrayPtr, Range rangeToClear);
        void deleteArray(std::string* arrayPtr);        

        // Size/Memory Functions
        void setArraySize(int newSize);
        bool isArrayFull();

        void allocateMoreMem(int newSize);
        void checkMem();

        // Index Functions
        void setIndex(int index, std::string value);
        
        void resetElementCount();
        void setElementCount(bool increment);

        std::string getIndex(int index); 

        int findEmptyIndex();

	public:
        ArrayList(int size);

        std::string getElement(int index);

        int getArraySize();
        int getElementCount();

        void insertElement(int index, std::string value);

		void addElement(std::string value);
        void addIndecies(int numOfIndecies);

        int findEmpty();
		void deleteElement(int index);
		void clearElements(Range rangeToClear);

        ~ArrayList();
};

#endif