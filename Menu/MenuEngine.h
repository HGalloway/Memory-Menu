#ifndef MENUENGINE_H
#define MENUENGINE_H

#include <map>
#include <string>

#include <cctype>
#include <exception>

#include "ArrayList.c++"
#include "MenuIO.c++"

#include "Command.c++"
#include "Add.c++"
#include "Delete.c++"
#include "Show.c++"
#include "Clear.c++"

// TODO:
//  implement functions
//  debug

class MenuEngine {
    private:
        static MenuEngine* instance;
        MenuIO* ioInstance;
        
	    std::map<std::string, std::shared_ptr<Command>> functionMap;
	    
        std::shared_ptr<ArrayList> arrayList; 

        MenuEngine();

        void mapFunctions();

        std::shared_ptr<Command> currentCommand;
        bool skipExecution = false; 
        void executeCommand();
        void parseCommand();

        void executeFunction();
        void setCurrentCommand(std::string command);

        void input();

        void run();

    public:
        static MenuEngine* getInstance();

        void start();

        ~MenuEngine();
};

#endif