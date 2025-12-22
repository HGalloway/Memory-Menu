#include "IOInterupt.h"

bool IOInterupt::getInterupt(char interuptLetter) {
    bool interuptValue;
    switch (interuptLetter) {
    case 'i':
        interuptValue = interupts.inputInterupt;
        break;
    case 'p':
        interuptValue = interupts.parseInterupt;
        break;
    }
    return interuptValue;
}

void IOInterupt::setInterupt(char interuptLetter, bool interuptValue) {
    switch (interuptLetter) {
    case 'i':
        interupts.inputInterupt = interuptValue;
        break;
    case 'p':
        interupts.parseInterupt = interuptValue;
        break;
    case 'a':
        interupts.inputInterupt = interuptValue;
        interupts.parseInterupt = interuptValue;
        break;
    }
}