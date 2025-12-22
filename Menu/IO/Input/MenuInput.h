#ifndef MenuInput_H
#define MenuInput_H

#include "Queue.c++"
#include "IOInterupt.h"
#include <string>
#include "TrieNode.c++"
#include <vector>
#include "Range.h"
#include "CommandKeywords.h"
#include "MenuOutput.h"

#include <cctype>
#include <algorithm>

#include <iostream>
#include <exception>

class MenuInput : public Queue {
    private:
        IOInterupt interupts;
        MenuOutput* outputInstance;
	    std::string inputString;
	    TrieNode* inputTree;

        int pairCount;
        std::vector<Range> indexPairs;
        Range currentPair;

        int lastSpace, endDiff = 0, inputLength;
        struct parseFlags {
            bool isQuote, findSpace;
        };
        parseFlags flags = { false, false };

        CommandKeywords hashCommandString(std::string command);
        std::string setErrorCommand(std::string errorMessage);
        std::string stringToUpper(std::string string);

        void resetPairs();

        void getWorkingString(std::string* workingString);
        void popPairs(int* start, int* end);
        void separateIntoQueue(std::string inputString);

        int offsetStart(int start);
        void pushCurrentPair();
        void pushPair(int start, int end);
        void pushQuotePair(int value, parseFlags* flags);
        void findDelimiter(char currentChar, int currentPos);
        void pushFinalPair(char currentChar, int currentPos);
        void findStrings(std::string inputString);

    public:
        MenuInput(MenuOutput* outputInstance);
        
        CommandKeywords getCommandKeyword();

        void parseInput();
        void getInput();
        void clearInput();

        TrieNode* getInputTree();
};

#endif 
