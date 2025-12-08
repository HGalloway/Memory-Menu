#include "TrieNode.h"

// TODO: Think about possibly separating functions into a TrieRoot class and making TrieNode just carry children and isLeaf
TrieNode::TrieNode() {
	for (int i = 0; i < 26; i++) {
		children[i] = nullptr;
	}
}

void TrieNode::setIndex(TrieNode* leaf, int index) {
	leaf->arrayIndex = index;
}

TrieNode* TrieNode::insertKey(TrieNode* root, const std::string& key) {
	TrieNode* currentNode = root;
	for (char c : key) {
		if (currentNode->children[c - 'a'] == nullptr) {
			TrieNode* newNode = new TrieNode();
			currentNode->children[c - 'a'] = newNode;
		}
		currentNode = currentNode->children[c - 'a'];
	}
	currentNode->isLeaf = true;
	return currentNode;
}

TrieNode* TrieNode::searchForKey(TrieNode* root, const std::string& key) {
	TrieNode* currentNode = root;
	for (char c : key) {
		if (currentNode->children[c - 'a'] == nullptr) {
			return nullptr;
		}
		currentNode = currentNode->children[c - 'a'];
	}
	return currentNode;
}

TrieNode* TrieNode::searchForPrefix(TrieNode* root, const std::string& prefix) {
	return searchForKey(root, prefix);
}

bool TrieNode::isEmpty(TrieNode* root) {
	for (int i = 0; i < ALPHABET_SIZE; i++) {
		if (root->children[i]) {
			return false;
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

		if (isEmpty(root)) {
			delete root;
			root = nullptr;
		}
		return root;
	}

	int index = key[depth] - 'a';
	root->children[index] = deleteKey(root->children[index], key, depth + 1);

	if (isEmpty(root) && root->isLeaf == false) {
		delete root;
		root = nullptr;
	}

	return root;
}

TrieNode::~TrieNode() {

}