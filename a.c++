#include "MenuEngine.c++"
using namespace std; 

// TODO: structure project inside Menu folder
int main() {
    MenuEngine* menuInstance = MenuEngine::getInstance();
    menuInstance->start();

    delete menuInstance;

    return 0;
}