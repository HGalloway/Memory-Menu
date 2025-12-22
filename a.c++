#include "MenuEngine.c++"
using namespace std; 

int main() {
    MenuEngine* menuInstance = MenuEngine::getInstance();
    menuInstance->start();

    delete menuInstance;

    return 0;
}