#include "MenuOutput.h"
#include <Windows.h>
#undef DELETE
#undef ERROR
#undef max

int MenuOutput::getWindowWidth() {
    CONSOLE_SCREEN_BUFFER_INFO consoleBuffer;
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    if (GetConsoleScreenBufferInfo(hConsole, &consoleBuffer)) {
        return consoleBuffer.srWindow.Right - consoleBuffer.srWindow.Left + 1;
    }
    else {
        // Handle error
    }
    return -1;
}

MenuOutput::MenuOutput() {
    instance = this;
}

MenuOutput* MenuOutput::getOutputInstance() {
    return instance;
}

void MenuOutput::clearScreen() {
    print("\033[2J\033[H");
}

void MenuOutput::clearLine() {
    print("\033[2K\r");
}

void MenuOutput::printUpdate(std::string output) {
    clearLine();
    print(output);
}

void MenuOutput::print(std::string output) {
    std::cout << output;
}

void MenuOutput::blockStart() {
    print("| ");
}

void MenuOutput::printBlock(std::string output) {
    output = output + " | ";
    print(output);
}

void MenuOutput::newLine() {
    std::cout << std::endl;
}

void MenuOutput::prompt() {
    print(">>> ");
}

//void MenuOutput::prompt(std::string output) {
//    output = ">>> " + output;
//    print(output);
//    newLine();
//}

void MenuOutput::promptError(std::string message) {
    message = "!>> " + message;
    print(message);
    newLine();
}

void MenuOutput::promptQuestion(std::string message) {
    message = "?>> " + message;
    print(message);
    newLine();
}

void MenuOutput::titledPrompt(std::string title, std::string message) {
    message = ">>> " + title + ": " + message;
    newLine();
    print(message);
    newLine();

}