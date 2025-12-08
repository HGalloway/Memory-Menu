#include "Delete.h"

Delete::Delete(ArrayList* list) {
	inputTree = ioInstance->getInputTree();
	listInstance = list;
}

void Delete::deleteElement(int index) {
	inputTree->deleteKey(listInstance->getElement(index));
	listInstance->deleteElement(index);
}

void Delete::getRange(Range* range) {
	if (first < last) {
		range.setRange(first, last);
	}
	else {
		range.setRange(last, first);
	}
}

int Delete::getFirst(int hyphenIndex, char currentChar) {
	int first;
	for (int n = 0; n <= hyphenIndex - 1; n++) {
		if (n > 1) {
			first = first + ((int)(currentChar)*pow(10, n));
			continue;
		}
		first = first + (int)(currentChar);
	}
	return first;
}

int Delete::getLast(int lastIndex, char currentChar) {
	int last;
	for (int n = hyphenPos + 1; n <= lastIndex - 1; n++) {
		if (n == stringLength - 1) {
			last = last + (int)(currentChar);
			continue;
		}
		last = last + ((int)(currentChar)*pow(10, n));
	}
	return last;
}

Range Delete::getRange(std::string* currentString) {
	Range newRange;
	char currentChar;
	int first, last, stringLength = currentString->length();
	for (int stringIndex = 0; stringIndex <= stringLength - 1; stringIndex++) {
		currentChar = currentString->at(stringIndex);
		if (std::isalpha(currentChar)) {
			ioInstance->promptError("Cannot delete range | Letter in range!: " + currentString); //Would be great if we could put a little ^ under where the range went wrong
			break;
		}
		if (currentChar == '-') {
			first = getFirst(stringIndex, currentChar);
			continue;
		}
		if (stringIndex == stringLength - 1) {
			last = getLast(stringLength, currentChar);
			continue;
		}		
	}
	setRange(&newRange);
	return newRange;
}

void Delete::deleteByRange(std::string range) {
	Range pair = getRange(range);
	for (int rangeIndex = pair.getStart(); rangeIndex <= pair.getEnd(); rangeIndex++) {
		deleteElement(rangeIndex);
	}
}

void Delete::deleteByIndex(int index) {
	deleteElement(index);
}

void Delete::deleteByWord(std::string* word) {
	TrieNode* currentLeaf = inputTree->searchForKey(inputTree, word);
	if (currentLeaf->isLeaf == true) {
		deleteElement(currentLeaf->arrayIndex);
	}
	else {
		ioInstance->promptError("Word/Sentence not found!: " + word);
	}
}

// Do we want to allow delete through indexing or through specific reference?
// delete 1 | delete 4-6
// delete gay and cringe
void Delete::execute() {
	std::string* currentString;
	char currentChar;
	int inputCount = ioInstance->getCount();
	for (int queueIndex = 0; queueIndex <= inputCount; queueIndex++) {
		currentString = ioInstance->pop(queueIndex);
		currentChar = currentString->at(0);
		if (std::isalpha(currentChar)) {
			deleteByWord(currentString);
			continue;
		}
		else if (std::isdigit(currentChar)) { // Position above alpha incase byrange fails and they actually passed in a word that starts with a number
			if (currentString->length() > 1) {
				deleteByRange(currentString);
				continue;
			}
			else {
				deleteByIndex((int)currentString);
				continue;
			}
		}
	}
}

// TODO: Implement help function after command implmentation and output revamp.
void Delete::help() {

}

Delete::~Delete() {

}