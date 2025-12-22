#include "MenuIO.h"

MenuIO* MenuIO::instance = nullptr;

MenuIO::MenuIO() : MenuOutput(), MenuInput(getOutputInstance()) {}

MenuIO* MenuIO::getInstance() {
    if (instance == nullptr) {
        instance = new MenuIO();
    }
    return instance;
}

MenuIO::~MenuIO() {}