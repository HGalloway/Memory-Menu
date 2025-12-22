#include "MenuEngine.h"

MenuEngine* MenuEngine::instance = nullptr;

MenuEngine::MenuEngine() {
    arrayList = std::make_shared<ArrayList>(10);
    ioInstance = MenuIO::getInstance();
    mapFunctions();
}

void MenuEngine::mapFunctions() {
    functionMap["ADD"] = std::make_shared<Add>(arrayList.get());
    functionMap["DELETE"] = std::make_shared<Delete>(arrayList.get());
    functionMap["SHOW"] = std::make_shared<Show>(arrayList.get());
    functionMap["CLEAR"] = std::make_shared<Clear>(arrayList.get());
}

void MenuEngine::executeCommand() {
    if (skipExecution != true) {
        currentCommand.get()->execute();
    }
    else {
        skipExecution = false;
    }
}

void MenuEngine::setCurrentCommand(std::string command) {
    if (currentCommand != functionMap[command]) {
        currentCommand = functionMap[command];
    }
}

void MenuEngine::parseCommand() { // TODO: Add Save & Load functions
    switch (ioInstance->getCommandKeyword()) { 
        case CommandKeywords::ADD:
            setCurrentCommand("ADD");
            break;
        /*case CommandKeywords::INSERT:
            ioInstance->prompt("Inserting");
            break;*/
        case CommandKeywords::DELETE:
            setCurrentCommand("DELETE");
            break;
        case CommandKeywords::SHOW:
            setCurrentCommand("SHOW");
            break;
        /*case CommandKeywords::COUNT:
            ioInstance->prompt("Counting");
            break;*/
        case CommandKeywords::CLEAR:
            setCurrentCommand("CLEAR");
            break;
        case CommandKeywords::UNKNOWN:
            skipExecution = true;
            ioInstance->promptError("No command found. Please try again.");
            break;
        case CommandKeywords::ERROR:
            skipExecution = true;
            // TODO : Implement and error class and allow for reading queue as error message
            break;
    }
    executeCommand();
}

void MenuEngine::input() {
    ioInstance->getInput();
    ioInstance->parseInput();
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