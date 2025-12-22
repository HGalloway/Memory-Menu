#include "Delete.h"

Delete::Delete(ArrayList* list) {
	inputTree = ioInstance->getInputTree();
	listInstance = list;
}

void Delete::deleteElement(int index) {
	try {
		if (index >= 0 && index <= (listInstance->getArraySize() - 1)) {
			inputTree->deleteKey(inputTree, listInstance->getElement(index));
			listInstance->deleteElement(index);
		}
		else {
			throw std::length_error("");
		}
	}
	catch (std::length_error lengthError) {
		errorMessage = "Cannot delete at " + std::to_string(index) + " index!: Index out of bounds.";
		ioInstance->promptError(errorMessage);
	}
}

bool Delete::validDeletionRange(Range* deletionRange) {
	if (deletionRange->getStart() < 1) {
		return false;
	}
	else if (deletionRange->getEnd() > listInstance->getArraySize()) {
		return false;
	}
	return true;
}

Range* Delete::setDeletionRange(int first, int last) {
	Range* newRange;
	if (first < last) {
		newRange->setRange(first, last);
	}
	else {
		newRange->setRange(last, first);
	}
	return newRange;
}

int Delete::getIndexValue(Range range, std::string* inputString) {
	std::string indexString;
	int start = range.getStart(), end = range.getEnd();
	for (int n = start; n <= end; n++) {
		indexString = indexString + (*inputString)[n];
	}
	return std::stoi(indexString);
}

Range* Delete::getRange(std::string* indexString, int hyphenPos) {
	Range indexPair;
	int first, last, firstPos, lastPos;
	int* changeValue;
	for (int i = 0; i <= 1; i++) {
		if (i == 0) {
			firstPos = 0;
			lastPos = hyphenPos - 1;
			changeValue = &first;
		}
		else {
			firstPos = hyphenPos + 1;
			lastPos = indexString->length();
			changeValue = &last;
		}
		
		indexPair.setRange(firstPos, lastPos);
		*changeValue = getIndexValue(indexPair, indexString);
	}
	return setDeletionRange(first,last);
}

void Delete::deleteByRange(std::string* range, int hyphenPos) {
	Range* pair = getRange(range, hyphenPos);
	if (validDeletionRange(pair) == true) {
		for (int rangeIndex = pair->getStart(); rangeIndex <= pair->getEnd(); rangeIndex++) {
			/*rangeIndex = (rangeIndex > 1) ? rangeIndex - 1 : rangeIndex;*/
			deleteElement(rangeIndex - 1);
		}
	}
	else {
		errorMessage = "Cannot delete between " + std::to_string(pair->getStart()) + " & " + std::to_string(pair->getEnd()) + "!: Index out of bounds.";
		ioInstance->promptError(errorMessage);
	}

}

void Delete::deleteByIndex(std::string* indexString) {
	int index = std::stoi((*indexString));
	// if index is >= 1 && index is <= listInstance->getArraySize() - 1
	deleteElement(index - 1);
}

int Delete::getHyphen(std::string* indexString) {
	char currentChar;
	int indexStrLength = indexString->length() - 1;
	for (int i = 0; i <= indexStrLength; i++) {
		currentChar = (*indexString)[i];
		if (std::isdigit(currentChar)) {
			continue;
		}
		if (currentChar == '-') {
			if (i > 0 && i < indexStrLength) {
				return i;
			}
			else {
				return -1;
			}
		}
		else if (std::isalpha(currentChar) || inputTree->isSymbol(currentChar)) { //or isSymbol | maybe implement with getSymbolPosition in trie
			return -1;
		}
	}
	return 0;
}


void Delete::deleteByWord(std::string* word) {
	TrieNode* currentLeaf = inputTree->searchForKey(inputTree, *(word));
	if (currentLeaf != nullptr && currentLeaf->isLeaf == true) {
		deleteElement(currentLeaf->arrayIndex);
	}
	else {
		errorMessage = "Word/Sentence not found!: " + *(word);
		ioInstance->promptError(errorMessage);
	}
}

void Delete::execute() {
	std::string* currentString;
	char currentChar;
	int inputCount = ioInstance->getCount();
	if (inputCount > 0) {
		for (int queueIndex = 0; queueIndex < inputCount; queueIndex++) {
			currentString = ioInstance->pop();
			currentChar = currentString->at(0);

			int hyphenPos = getHyphen(currentString);
			switch (hyphenPos) {
				case -1:
					deleteByWord(currentString);
					break;
				case 0:
					deleteByIndex(currentString);
					break;
				default:
					deleteByRange(currentString, hyphenPos);
			}
		}
	}
	else {
		ioInstance->promptError("Please provide a position, a range of positions, or an element!");
		help();
	}
}

void Delete::help() {

}

Delete::~Delete() {

}