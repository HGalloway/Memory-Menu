#include "TrieNode.h"

TrieNode::TrieNode() {
	for (int i = 0; i < SYMBOL_SIZE; i++) {
		if (i < ALPHABET_SIZE) {
			if (i < 10) {
				ints[i] = nullptr;
			}
			lower[i] = nullptr;
			upper[i] = nullptr;
		}
		symbols[i] = nullptr;
	}

	setSymbolRanges();
}

void TrieNode::setIndex(TrieNode* leaf, int index) {
	leaf->arrayIndex = index;
}

void TrieNode::setSymbolRanges() {
	symbolRanges[0].setRange('!', '/');
	symbolRanges[1].setRange(':', '@');
	symbolRanges[2].setRange('[', '`');
	symbolRanges[3].setRange('{', '~');

}

//void TrieNode::insert(TrieNode* currentNode, Range treePos) {
//	TrieNode* newNode = new TrieNode();
//	currentNode->branches[treePos.getStart()][treePos.getEnd()] = newNode;
//	currentNode = currentNode->branches[treePos.getStart()][treePos.getEnd()];
//}

bool TrieNode::isSymbol(char symbol) {
	if (getSymbolPosition(symbol) == -1) {
		return false;
	}
	return true;
}

int TrieNode::getSymbolPosition(char symbol) {
	int indexDiff = 0, indexPos;
	for (int i = 0; i <= 3; i++) {
		if (symbol <= symbolRanges[i].getEnd()) {
			indexPos = indexDiff + (symbol - symbolRanges[i].getStart());
			return indexPos;
		}
		else {
			indexDiff = indexDiff + (symbolRanges[i].getEnd() - symbolRanges[i].getStart());
		}
	}
	return -1;
}

TrieNode* TrieNode::insertSymbol(TrieNode* currentNode, char currentChar) {
	int indexPos = getSymbolPosition(currentChar);
	if (currentNode->symbols[indexPos] == nullptr) { // throw if symbol not found
		TrieNode* newNode = new TrieNode();
		currentNode->symbols[indexPos] = newNode;
	}
	return currentNode->symbols[indexPos];
}

TrieNode* TrieNode::insertAlpha(TrieNode* currentNode, char currentChar) {
	int indexPos;
	if (currentChar >= 'a') {
		indexPos = currentChar - 'a';
		if (currentNode->lower[indexPos] == nullptr) {
			TrieNode* newNode = new TrieNode();
			currentNode->lower[indexPos] = newNode;
		}
		return currentNode->lower[indexPos];
	}
	else if (currentChar >= 'A' && currentChar <= 'Z') {
		indexPos = currentChar - 'A';
		if (currentNode->upper[indexPos] == nullptr) {
			TrieNode* newNode = new TrieNode();
			currentNode->upper[indexPos] = newNode;
		}
		return currentNode->upper[indexPos];
	}
	throw std::exception();
}

TrieNode* TrieNode::insertDigit(TrieNode* currentNode, char currentChar) {
	int indexPos = currentChar - '0';
	if (currentNode->ints[indexPos] == nullptr) {
		TrieNode* newNode = new TrieNode();
		currentNode->ints[indexPos] = newNode;
	}
	return currentNode->ints[indexPos];
}

TrieNode* TrieNode::insertKey(TrieNode* root, const std::string& key) {
	TrieNode* currentNode = root; // We may be not inserting correctly
	for (char c : key) {
		if (std::isdigit(c)) {
			currentNode = insertDigit(currentNode, c);
		}
		else if (std::isalpha(c)) {
			currentNode = insertAlpha(currentNode, c);
		}
		else {
			currentNode = insertSymbol(currentNode, c);
		}
	}
	currentNode->isLeaf = true;
	return currentNode;
}

TrieNode* TrieNode::searchForKey(TrieNode* root, const std::string& key) {
	TrieNode* currentNode = root;
	int indexPos;
	for (char c : key) {
		if (std::isdigit(c)) {
			indexPos = c - '0';
			if (currentNode->ints[indexPos] == nullptr) {
				return nullptr;
			}
			currentNode = currentNode->ints[indexPos];
		}
		else if (std::isalpha(c)) {
			if (c >= 'a') { // TODO: Refactor to function
				indexPos = c - 'a';
				if (currentNode->lower[indexPos] == nullptr) {
					return nullptr;
				}
				currentNode = currentNode->lower[indexPos];
			}
			else if (c >= 'A' || c <= 'Z') {
				indexPos = c - 'A';
				if (currentNode->upper[indexPos] == nullptr) {
					return nullptr;
				}
				currentNode = currentNode->upper[indexPos];
			}
		}
		else {
			indexPos = getSymbolPosition(c);
			if (currentNode->symbols[indexPos] == nullptr) {
				return nullptr;
			}
			currentNode = currentNode->symbols[indexPos];
		} 
		
	}
	return currentNode;
}

TrieNode* TrieNode::searchForPrefix(TrieNode* root, const std::string& prefix) {
	return searchForKey(root, prefix);
}

bool TrieNode::isEmpty(TrieNode* root) {
	for (int i = 0; i < SYMBOL_SIZE; i++) {
		if (i < 10) {
			if (root->ints[i]) {
				return false;
			}
		}
		else if (i <= ALPHABET_SIZE) {
			if (root->lower[i] || root->upper[i]) {
				return false;
			}
		}
		else {
			if (root->symbols[i]) {
				return false;
			}
		}
		
	}
	return true;
}

TrieNode* TrieNode::deleteKey(TrieNode* root, const std::string& key, int depth) {
	TrieNode* currentNode = root;
	char currentChar;
	
	if (!root) {
		return nullptr;
	}
	
	if (depth == key.size()) {
		if (root->isLeaf) {
			root->isLeaf = false;
		}

		if (isEmpty(root) == true) {
			delete root;
			root = nullptr;
		}
		return root;
	}
	currentChar = key[depth];
	int indexPos;
	if (std::isdigit(currentChar)) {
		indexPos = currentChar - '0';
		root->ints[indexPos] = deleteKey(root->ints[indexPos], key, depth + 1);
	}
	else if (std::isalpha(currentChar)) {
		if (currentChar >= 'a') {
			indexPos = currentChar - 'a';
			root->lower[indexPos] = deleteKey(root->lower[indexPos], key, depth + 1);
		}
		else if (currentChar >= 'A' || currentChar <= 'Z') {
			indexPos = currentChar - 'A';
			root->upper[indexPos] = deleteKey(root->upper[indexPos], key, depth + 1);
		}
	}
	else {
		indexPos = getSymbolPosition(currentChar);
		root->symbols[indexPos] = deleteKey(root->symbols[indexPos], key, depth + 1);
	}
	

	if (isEmpty(root) == true && root->isLeaf == false) {
		if (depth > 0) {
			delete root;
			root = nullptr;
		}
	}

	return root;
}

TrieNode::~TrieNode() {

}