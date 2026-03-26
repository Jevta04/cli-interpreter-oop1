#pragma once

#include <string>
#include <vector>
#include "InputHandler.h"
#include "ErrorHandler.h"

class Commands {
public:
    Commands(InputHandler& handler, ErrorHandler& eh)
        : inputHandler(handler), errorHandler(eh) {
    }
    // izvrsavanje jedne komande i cevovoda
    void execute(const Command& cmd);
    void executePipeline(const std::vector<Command>& commands);

    bool getShouldExit() const { return shouldExit; }
    std::string getPrompt() const { return isPrompted ? newPrompt : "$"; }

private:
    InputHandler& inputHandler;
    ErrorHandler& errorHandler;

    // pomocne varijabile
    bool isPrompted = false;
    std::string newPrompt = "$";
    bool shouldExit = false;

    // implementacija komandi
    void echo(const std::string& args);
    void prompt(const std::string& arg);
    void time();
    void date();
    void touch(const std::string& filename);
    void truncate(const std::string& filename);
    void rm(const std::string& filename);
    void tr(const std::string& inputText, const std::string& what, const std::string& with);
    void head(const std::string& option, const std::string& args);
    void batch(const std::vector<std::string>& lines);
    void wc(const std::string& opt, const std::string& args);
    void exit();

    void writeToFile(const std::string& fileName, const std::string& content, bool append);
};


/* da bih dodao novu komandu, moram uraditi sledece:
1. u commands.h je kreirati u private delu
2. dodati u enum u inputhandler.h, dodati u switch u commands.cpp
3. dodati je u getCommandType i getMeta - dodati odredjene bool dodatke
4. ako treba neko posebno citanje napraviti novi parser
5. kreirati samu funkciju u commands.cpp
*/