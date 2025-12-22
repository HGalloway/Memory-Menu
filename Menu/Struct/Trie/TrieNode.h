#ifndef TrieNode_H
#define TrieNode_H

#include <string>
#include "Range.h"

class TrieNode {
	private:
		static const int ALPHABET_SIZE = 25, SYMBOL_SIZE = 35;
		
		bool isEmpty(TrieNode* root);
	public:
		TrieNode* ints[10];
		TrieNode* lower[ALPHABET_SIZE];
		TrieNode* upper[ALPHABET_SIZE];
		TrieNode* symbols[SYMBOL_SIZE];
		bool isLeaf = false;
		int arrayIndex = -1;

		TrieNode();

		void setIndex(TrieNode* leaf, int index);

		Range symbolRanges[4];
		void setSymbolRanges();

		bool isSymbol(char symbol);
		int getSymbolPosition(char symbol);
		TrieNode* insertSymbol(TrieNode* currentNode, char currentChar);
		TrieNode* insertAlpha(TrieNode* currentNode, char currentChar);
		TrieNode* insertDigit(TrieNode* currentNode, char currentChar);
		TrieNode* insertKey(TrieNode* root, const std::string& key);
		TrieNode* searchForPrefix(TrieNode* root, const std::string& prefix);
		TrieNode* searchForKey(TrieNode* root, const std::string& key);
		TrieNode* deleteKey(TrieNode* root, const std::string& key, int depth = 0);
		
		~TrieNode();

};

#endif