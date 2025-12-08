#include "Add.h"

Add::Add(ArrayList* list) {
	inputTree = ioInstance->getInputTree();
	listInstance = list;
}

void Add::add(std::string word) {
	TrieNode* leafNode;
	int index;
	index = listInstance->addElement(word);
	leafNode = inputTree->insertKey(inputTree, word);
	leafNode->setIndex(leafNode, index);
}

void Add::checkLast(std::string word) {
	if (pullLast == true) {
		add(word);
		pullLast = false;
	}
}

void Add::execute() { 
	std::string word;
	int count = ioInstance->getCount(), skippedPosition;
	try {
		checkLast(word);
		for (int i = 0; i < count; i++) {
			word = *(ioInstance->pop());
			add(word);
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