//#include "MenuEngine.c++"
#include "TrieNode.c++"
#include <string>
#include <iostream>
using namespace std; 

// TODO: structure project inside Menu folder
int main() {
    /*MenuEngine* menuInstance = MenuEngine::getInstance();
    menuInstance->start();
    menuInstance->

    delete menuInstance;*/

    string keys[] = { "the", "a", "there",
                      "answer", "any", "by",
                      "bye", "their", "hero", "heroplane" }; // TODO: Analyze hero and heroplane insert and deletion to understand how this structure works exactly
    int n = sizeof(keys) / sizeof(keys[0]);

    TrieNode* trie = new TrieNode();

    for (int i = 0; i < n; i++)
        trie->insertKey(trie, keys[i]);

    trie->searchForKey(trie, keys[0]) ? cout << "Yes\n" : cout << "No\n";

    trie->searchForKey(trie, "gay") ? cout << "Yes\n" : cout << "No\n";

    trie->deleteKey(trie, keys[9]);
    trie->searchForKey(trie, keys[8]) ? cout << "Yes\n" : cout << "No\n";

    return 0;
}