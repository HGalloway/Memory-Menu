#ifndef MENUIO_H
#define MENUIO_H

#include <iostream>

#include <string>
#include "TrieNode.c++"
#include <vector>
#include <map> 
#include "Queue.c++"
#include "Range.c++"


#include <utility> //
#include <limits> //

#include <cctype>
#include <algorithm>
#include "CommandKeywords.h"

#include <exception>


// Please for the love of god split input and output into base classes and allow this to be the derivitive collective class
class MenuIO : public Queue { // May need function to pass instance or payload of queue 
    private:
        static MenuIO* instance;
        std::string inputString;
        TrieNode* inputTree;

        struct interuptFlags {
            bool inputInterupt, outputInterupt, parseInterupt;
        };
        interuptFlags interupts = { false, false, false };

        int pairCount;
        std::vector<Range> indexPairs;
        Range currentPair;

        int lastSpace, endDiff = 0, inputLength;
        struct parseFlags {
            bool isQuote, findSpace;
        };
        parseFlags flags = { false, false };
        
    
        MenuIO(int size);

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
    
    protected:
        

    public:
        static MenuIO* getInstance(int queueSize);

        TrieNode* getInputTree();

        CommandKeywords hashCommandString(std::string command);
        std::string stringToUpper(std::string string);
        std::string getCommandKeyword();

        bool getInterupt(char inputOrOutput);
        void setInterupt(char inputOrOutput, bool interuptValue);

        void prompt(); 
        void prompt(std::string output);
        void promptError(std::string message);
        void titledPrompt(std::string title, std::string message);
        void outputInput(); // For testing only
        
        void parseInput();
        void getInput();
        void clearInput();

        ~MenuIO();
};

#endif 