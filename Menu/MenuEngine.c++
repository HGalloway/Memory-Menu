#include "MenuEngine.h"

MenuEngine* MenuEngine::instance = nullptr;

MenuEngine::MenuEngine() {
    arrayList = std::make_shared<ArrayList>(10);
    ioInstance = MenuIO::getInstance(10);
    mapFunctions();
}

void MenuEngine::mapFunctions() {
    functionMap["ADD"] = std::make_shared<Add>(arrayList.get());
    functionMap["SHOW"] = std::make_shared<Show>(arrayList.get());
    functionMap["DELETE"] = std::make_shared<Delete>(arrayList.get());
}

void MenuEngine::parseCommand() { // TODO: Fix comments
    command = ioInstance->getCommandKeyword();
    switch (ioInstance->hashCommandString(command)) { // Hash inside get command
        case CommandKeywords::ADD:
            if (currentCommand != functionMap["ADD"]) {
                currentCommand = functionMap["ADD"];
            }
            break;
        /*case CommandKeywords::INSERT:
            ioInstance->prompt("Inserting");
            break;*/
        case CommandKeywords::DELETE:
            if (currentCommand != functionMap["DELETE"]) {
                currentCommand = functionMap["DELETE"];
            }
            break;
        case CommandKeywords::SHOW:
            if (currentCommand != functionMap["SHOW"]) {
                currentCommand = functionMap["SHOW"];
            }
            break;
        /*case CommandKeywords::COUNT:
            ioInstance->prompt("Counting");
            break;*/
        /*case CommandKeywords::CLEAR:
            ioInstance->prompt("Clearing");
            break;*/
        case CommandKeywords::UNKNOWN:
            unknownCommand = true;
            ioInstance->promptError("No command found. Please try again.");
            break;
        case CommandKeywords::ERROR:
            unknownCommand = true;
            break;
    }
    if (unknownCommand != true) {
        currentCommand.get()->execute();
    }
    else {
        unknownCommand = false;
    }
}

void MenuEngine::input() {
    ioInstance->getInput();
    ioInstance->parseInput(); // Final pair not trimming properly | trace for insight
    parseCommand();
    ioInstance->clearInput();
}

void MenuEngine::run() {
    while (true) {        
        input();
	}
};

MenuEngine* MenuEngine::getInstance() {
    if (instance == nullptr) {
        instance = new MenuEngine();
    }
    return instance;
}

void MenuEngine::start() {
    run();
}

MenuEngine::~MenuEngine() {
    delete instance;
}