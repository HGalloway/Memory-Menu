#ifndef TrieNode_H
#define TrieNode_H

#include <string>

class TrieNode {
	private:
		static const int ALPHABET_SIZE = 26;
		bool isEmpty(TrieNode* root);
	public:
		TrieNode* children[ALPHABET_SIZE];
		bool isLeaf = false;

		TrieNode();

		void insertKey(TrieNode* root, const std::string& key);
		bool searchForPrefix(TrieNode* root, const std::string& prefix);
		bool searchForKey(TrieNode* root, const std::string& key);
		TrieNode* deleteKey(TrieNode* root, const std::string& key, int depth = 0);
		
		~TrieNode();

};

#endif