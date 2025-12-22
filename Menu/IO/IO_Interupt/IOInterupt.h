#ifndef IOINTERUPT_H
#define IOINTERUPT_H

class IOInterupt {
    private:
        struct interuptFlags {
            bool inputInterupt, parseInterupt; // TODO: Remove outputInterupt and implement directly in the MenuInput object
        };
        interuptFlags interupts;
    public:
        bool getInterupt(char inputOrOutput);
        void setInterupt(char inputOrOutput, bool interuptValue);
};
#endif