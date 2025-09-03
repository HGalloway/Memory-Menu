#ifndef ARRAY_H
#define ARRAY_H

#include <string>
#include <memory>

class Array {
	private: 
		static Array* instance;
        std::string* userArray;

        int arraySize;
        int sizeMod;
        int emptyIndicesLeft;
		int greatestIndexAccessed;
		std::string emptyIndexString;

		Array();

        // Array Functions

        void setArrayInstance(std::string* arrayPtr);
        std::string* getArrayInstance();

        std::string* createArray(int size);
        void copyArray(std::string* arrayPtr);

        void clearArray(std::string* arrayPtr, int* range);
        void deleteArray(std::string* arrayPtr);        

        // Size/Memory Functions

        void setArraySize(int newSize);
        bool isArrayFull();

        void allocateMoreMem(int newSize);
        void checkMem();

        // Index Functions

        void setIndex(int index, std::string value);
        
        void setIndexAccessed(int index);

        std::string getIndex(int index); 

        int findEmptyIndex();

        Array(const Array&) = delete;
        Array& operator=(const Array&) = delete;

	public:
		static void* getInstance();

        std::string* getArrayCopy();

        std::string getElement(int index);

        int getArraySize();
		
		void addElement(std::string value);
        void insertElement(int index, std::string value);

        void addIndecies(int numOfIndecies);

        int* createRange(int minValue, int maxValue);

		void deleteElement(int index);
		void clearElements(int* range);

        ~Array();
};

#endif