#pragma once  // sprecava visestruko ukljuvcivanje fajla pri kompajliranju

#include "InputHandler.h"
#include "Commands.h"
#include "ErrorHandler.h"

class Interpreter {
public:
    Interpreter();     // konstruktor
    void interpret();  // pokrece glavnu petlju programa

private:
    // Članovi klase koji predstavljaju komponente interpretera
    InputHandler inputHandler;
    Commands commands;
    ErrorHandler errorHandler;
};
