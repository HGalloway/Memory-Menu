#include "Show.h"
Show::Show(ArrayList* list) {
	listInstance = list;
}

void Show::execute() { // TODO: trace why we end up getting an extra index on output, even when array is seemingly full
    int currLineSize = 2,
        indexLength = 0,
        windowWidth = ioInstance->getWindowWidth(), 
        size = listInstance->getArraySize();
    std::string popped;
 
    ioInstance->blockStart();
    for (int i = 0; i <= size - 1; i++) {
        popped = listInstance->getElement(i);
        indexLength = popped.length();
        
        if ((currLineSize + (indexLength + 3)) > windowWidth) {
            ioInstance->newLine();
            ioInstance->blockStart();
            currLineSize = 2;
        }
        ioInstance->printBlock(popped);
        currLineSize = currLineSize + (indexLength + 3);
    }
    std::cout << std::endl;
}

void Show::help() {

}

Show::~Show() {

}