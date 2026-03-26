#include "Interpreter.h"
#include <iostream>

Interpreter::Interpreter()
    : errorHandler(),            // mora prvo da se inicijalizuje
    inputHandler(errorHandler), // InputHandler koristi ErrorHandler
    commands(inputHandler, errorHandler) // Commands koristi InputHandler i ErrorHandler
{
}

void Interpreter::interpret() {
    while (!commands.getShouldExit()) {
        // Ispis prompta
        std::cout << commands.getPrompt() << " ";

        std::string line = inputHandler.getInputLine();
        auto pipelineCommands = inputHandler.parsePipeline(line);

        // Preskoči prazne linije ili prazne pipeline komande
        if (line.empty() || pipelineCommands.empty()) continue;

        // Izvršenje programa
        commands.executePipeline(pipelineCommands);
    }
}

