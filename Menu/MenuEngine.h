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
#include "Show.c++"
#include "Delete.c++"


// #include "Add.c++" add back when implementing functions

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

        std::string command;
        std::shared_ptr<Command> currentCommand;
        bool unknownCommand = false; //Might be better as skipExecution
        void parseCommand();

        void executeFunction();

        void input();

        void run();

    public:
        static MenuEngine* getInstance();

        void start();

        ~MenuEngine();
};

#endif