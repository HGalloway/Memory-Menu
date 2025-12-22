#include "MenuInput.h"

MenuInput::MenuInput(MenuOutput* instance) : Queue(10) {
    interupts.setInterupt('a', false);
    outputInstance = instance;
	inputTree = new TrieNode();
	resetPairs();
}

CommandKeywords MenuInput::hashCommandString(std::string command) {
    if (command == "ADD") return CommandKeywords::ADD;
    if (command == "INSERT") return CommandKeywords::INSERT;
    if (command == "DELETE") return CommandKeywords::DELETE;
    if (command == "SHOW") return CommandKeywords::SHOW;
    if (command == "COUNT") return CommandKeywords::COUNT;
    if (command == "CLEAR") return CommandKeywords::CLEAR;
    if (command == "ERROR") return CommandKeywords::ERROR;
    return CommandKeywords::UNKNOWN;
}

std::string MenuInput::setErrorCommand(std::string errorMessage) {
    clear();
    push(errorMessage);
    return "ERROR";
}

std::string MenuInput::stringToUpper(std::string string) {
    std::transform(string.begin(), string.end(), string.begin(),
        [](unsigned char c) { return std::toupper(c); });
    return string;
}

void MenuInput::resetPairs() {
    pairCount = 0;
    indexPairs.clear();
}

void MenuInput::popPairs(int* start, int* end) {
    *start = indexPairs.at(0).getStart();
    *end = indexPairs.at(0).getEnd();
    indexPairs.erase(indexPairs.begin());
}

void MenuInput::getWorkingString(std::string* workingString) {
    int start, end;
    popPairs(&start, &end);
    *workingString = "";
    for (int i = start; i <= end; i++) {
        *workingString = *(workingString)+inputString.at(i);
    }
}

void MenuInput::separateIntoQueue(std::string inputString) {
    if (pairCount - 1 > getSize()) {
        throw std::length_error("Pairs outnumber queue size");
    }
    int size = static_cast<int>(indexPairs.size());
    std::string workingString;
    while (size != 0) {
        getWorkingString(&workingString);
        push(workingString); // if string is not null
        size = size - 1;
    }
    resetPairs();
}

int MenuInput::offsetStart(int start) {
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

void MenuInput::pushCurrentPair() {
    pairCount = pairCount + 1;
    indexPairs.push_back(currentPair);
}

void MenuInput::pushQuotePair(int value, parseFlags* flags) {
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

void MenuInput::pushPair(int start, int end) {
    currentPair.setRange(offsetStart(start), end);
    pushCurrentPair();
}

void MenuInput::findDelimiter(char currentChar, int currentPos) {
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
                lastSpace = currentPos; // TODO: strings attached to quotes without space will be ignored, fix
                flags.findSpace = false;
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

void MenuInput::pushFinalPair(char currentChar, int currentPos) {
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

void MenuInput::findStrings(std::string inputString) {
    inputLength = inputString.length() - 1;
    lastSpace = 0, endDiff = 0;
    flags = { false, false };
    resetPairs();

    char currentChar;
    for (int parsePosition = 0; parsePosition <= inputLength; parsePosition++) {
        currentChar = inputString.at(parsePosition);
        if (parsePosition == inputLength) {
            if (currentChar == ' ') {
                endDiff = endDiff + 1;
            }
            pushFinalPair(currentChar, parsePosition);
            continue;
        }
        // else if char = alphanumerical continue
        findDelimiter(currentChar, parsePosition);
    }
}

CommandKeywords MenuInput::getCommandKeyword() {
    std::string commandString = stringToUpper(*(pop()));
    if (interupts.getInterupt('p') != true) {
        if (getCount() < 0) {
            commandString = setErrorCommand("No input provided! Please try again.");
        }
    }
    else {
        interupts.setInterupt('p', false);
        commandString = setErrorCommand("");
    }
    return hashCommandString(commandString);
}

void MenuInput::parseInput() {
    try {
        //if (interupts.getInterupt('p') != true) {
            findStrings(inputString);
            separateIntoQueue(inputString);
        //}
    }
    catch (std::length_error lengthError) {
        extend(pairCount);
        interupts.setInterupt('a', true);
    }
    catch (std::invalid_argument message) {
        outputInstance->promptError(message.what());
    }
}

void MenuInput::getInput() {
    if (interupts.getInterupt('i') == false) {
        outputInstance->prompt();
        try {
            std::getline(std::cin, inputString, '\n');
            if (std::cin.fail()) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cin.clear();
                throw "No/Bad Input."; // throw better bitch
            }
        }
        catch (std::exception error) {
            outputInstance->promptError("Error with input");
        }
    }
    else {
        interupts.setInterupt('i', false);
    }
}

void MenuInput::clearInput() {
    clear();
}

TrieNode* MenuInput::getInputTree() {
    return inputTree;
}