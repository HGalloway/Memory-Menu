#include "Add.h"

Add::Add(ArrayList* list) {
	listInstance = list;
}

void Add::execute() { 
	std::string word;
	int count = ioInstance->getCount(), skippedPosition;
	try {
		if (pullLast == true) { // refactor to checkPullLast function
			listInstance->addElement(lastString);
			pullLast = false;
		}
		for (int i = 0; i < count; i++) {
			word = *(ioInstance->pop());
			listInstance->addElement(word);
		}
	}
	catch (std::length_error lengthError) {
		listInstance->addIndecies(ioInstance->getCount() + 1);
		lastString = word;
		pullLast = true;
		execute();
	}
}

void Add::help() {

}

Add::~Add() {

}