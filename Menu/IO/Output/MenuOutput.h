#ifndef MenuOutput_H
#define MenuOutput_H
#include <string>
#include <iostream>

class MenuOutput {
    private:
        MenuOutput* instance = nullptr;
        int prevUpdateLength;
	public:
        MenuOutput();
        MenuOutput* getOutputInstance();
        int getWindowWidth();

        void newLine(); // TODO: Update file structure

        void prompt();
        //void prompt(std::string output); 
        void promptError(std::string message);
        void promptQuestion(std::string message);
        void titledPrompt(std::string title, std::string message);

        void blockStart();
        void printBlock(std::string output);

        void printUpdate(std::string output);
        void print(std::string output);

        void clearLine();
        void clearScreen();
};
#endif