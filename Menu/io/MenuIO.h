#ifndef MENUIO_H
#define MENUIO_H

#include "MenuOutput_win.c++"
#include "MenuInput.c++"
#include "IOInterupt.c++"

class MenuIO : public MenuOutput, public MenuInput {
    private:
        static MenuIO* instance;
        
        MenuIO();
    public:
        static MenuIO* getInstance();

        ~MenuIO();
};

#endif 