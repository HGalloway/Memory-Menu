#include "MenuIO.h"

#include "TrieNode.h"

MenuIO* MenuIO::instance = nullptr;

MenuIO::MenuIO(int size) : Queue(size) {
    inputTree = new TrieNode();
    resetPairs();
}

void MenuIO::resetPairs() {
    pairCount = 0;
    indexPairs.clear();
}

void MenuIO::popPairs(int* start, int* end) {
    *start = indexPairs.at(0).getStart();
    *end = indexPairs.at(0).getEnd();
    indexPairs.erase(indexPairs.begin());
}

void MenuIO::getWorkingString(std::string* workingString) {
    int start, end;
    popPairs(&start, &end);
    *workingString = "";
    for (int i = start; i <= end; i++) {
        *workingString = *(workingString)+inputString.at(i);
    }
}

void MenuIO::separateIntoQueue(std::string inputString) {
    if (pairCount - 1  > getSize()) {
        throw std::length_error("Pairs outnumber queue size");
    }
    int size = static_cast<int>(indexPairs.size());
    std::string workingString; 
    while (size != 0) {
        getWorkingString(&workingString);
        push(workingString);
        size = size - 1;
    }
    resetPairs();
}

int MenuIO::offsetStart(int start) {
    int result = 0;
    if (start > 0) {
        result = start + 1;
    }
    else {
        result = start;
    }
    return result;
    //return (lastSpace > 0) ? lastSpace++ : lastSpace;
}

void MenuIO::pushCurrentPair() {
    pairCount = pairCount + 1;
    indexPairs.push_back(currentPair);
}

void MenuIO::pushQuotePair(int value, parseFlags* flags) {
    if (flags->isQuote == false) {
        currentPair.setStart(value + 1);
        pushCurrentPair();
    }
    else {
        indexPairs.back().setEnd(value - 1);
        flags->findSpace = true; //Why? If next character is space then this flag is needed to not push the last space to this space but make this the new last space. 
    }
    flags->isQuote = !flags->isQuote;
}

void MenuIO::pushPair(int start, int end) {
    currentPair.setRange(offsetStart(start), end);
    pushCurrentPair();
}

void MenuIO::findDelimiter(char currentChar, int currentPos) {
    switch (currentChar) {
        case '\"':
            pushQuotePair(currentPos, &flags);
            break;
        case ' ':
            if (inputString.at(currentPos + 1) == ' ') {
                endDiff = endDiff + 1;
                break;
            }
            else {
                if (flags.findSpace == true) {
                    lastSpace = currentPos;
                    flags.findSpace = false;
                    //endDiff = 0?
                    break;
                }
                else if (flags.isQuote == false && flags.findSpace == false) {
                    pushPair(lastSpace, (currentPos - endDiff) - 1);
                    lastSpace = currentPos;
                    endDiff = 0;
                    break;
                }
            }
            break;
    }
}

void MenuIO::pushFinalPair(char currentChar, int currentPos) {
    if (flags.isQuote == true) {
        if (currentChar == '\"') {
            pushQuotePair(currentPos, &flags);
        }
        else {
            throw std::invalid_argument("No closing quote! Please try again.");
        }
    }
    else {
        pushPair(lastSpace, (inputLength - endDiff));
    }
}

 void MenuIO::findStrings(std::string inputString) {
    inputLength = inputString.length() - 1;
    lastSpace = 0, endDiff = 0;
    flags = { false, false };
    resetPairs();

    char currentChar;
    for (int parsePosition = 0; parsePosition <= inputLength; parsePosition++) {
        currentChar = inputString.at(parsePosition);
        if (parsePosition == inputLength) { 
            pushFinalPair(currentChar, parsePosition);
            continue;
        }
        // else if char = alphanumerical continue
        findDelimiter(currentChar, parsePosition);
    }
}

MenuIO* MenuIO::getInstance(int queueSize) {
    if (instance == nullptr) {
        instance = new MenuIO(queueSize);
    }
    return instance;
}

TrieNode* MenuIO::getInputTree() {
    return inputTree;
}

CommandKeywords MenuIO::hashCommandString(std::string command) {
    if (command == "ADD") return CommandKeywords::ADD;
    if (command == "INSERT") return CommandKeywords::INSERT;
    if (command == "DELETE") return CommandKeywords::DELETE;
    if (command == "SHOW") return CommandKeywords::SHOW;
    if (command == "COUNT") return CommandKeywords::COUNT;
    if (command == "CLEAR") return CommandKeywords::CLEAR;
    if (command == "ERROR") return CommandKeywords::ERROR;
    return CommandKeywords::UNKNOWN;
}

std::string MenuIO::stringToUpper(std::string string) {
    std::transform(string.begin(), string.end(), string.begin(),
        [](unsigned char c) { return std::toupper(c); });
    return string;
}

std::string MenuIO::getCommandKeyword() {
    if (getInterupt('p') != true) {
        if (getCount() > 0) {
            return stringToUpper(*(pop()));
        }
        return *(get());
    }
    else {
        setInterupt('p', false);
        return "ERROR";
    }
}

bool MenuIO::getInterupt(char interuptLetter) {
    bool interuptValue;
    switch (interuptLetter) {
        case 'i':
            interuptValue = interupts.inputInterupt;
            break;
        case 'o':
            interuptValue = interupts.outputInterupt;
            break;
        case 'p':
            interuptValue = interupts.parseInterupt;
            break;
    }
    return interuptValue;
}

void MenuIO::setInterupt(char interuptLetter, bool interuptValue) {
    switch (interuptLetter) {
        case 'i':
            interupts.inputInterupt = interuptValue;
            break;
        case 'o':
            interupts.outputInterupt = interuptValue;
            break;
        case 'p':
            interupts.parseInterupt = interuptValue;
            break;
        case 'a':
            interupts.inputInterupt = interuptValue;
            interupts.outputInterupt = interuptValue;
            interupts.parseInterupt = interuptValue;
            break;
    }
}

void MenuIO::prompt() {
    std::cout << ">>> ";
}

void MenuIO::prompt(std::string output) {
    std::cout << ">>> " << output << std::endl;
}

void MenuIO::promptError(std::string message) {
    std::cout << "!>> " << message << std::endl;
}

void MenuIO::titledPrompt(std::string title, std::string message) {
    std::cout << std::endl << ">>> " << title << ": " << message << std::endl;
}

//Raw output function (std::string output, bool endl)

void MenuIO::outputInput() {
    if (getInterupt('o') != true) {
        int count = getCount(), size = getSize();
        std::string* popped;
        std::cout << "| ";
        for (int i = 0; i <= size; i++) {
            if (i < count) {
                popped = pop();
            }
            else {
                popped = get(i);
            }
            std::cout << *(popped) << " | ";
        }
        std::cout << std::endl;
        clear();
    }
    else {
        setInterupt('o', false);
    }
}

void MenuIO::parseInput() { 
    try {
        findStrings(inputString);
        separateIntoQueue(inputString);
    }
    catch (std::length_error lengthError) { 
        extend(pairCount); 
        setInterupt('a', true);
    }
    catch (std::invalid_argument message) { 
        promptError(message.what());
        setInterupt('o', true);
    }
}

void MenuIO::getInput() {
    if (getInterupt('i') == false) {
        prompt();
        std::getline(std::cin, inputString, '\n');
        if (std::cin.fail()) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cin.clear();
            throw "No/Bad Input."; // throw better bitch
        }
    }
    else {
        setInterupt('i', false);
    }
}

void MenuIO::clearInput() {
    clear();
}

MenuIO::~MenuIO() {

}