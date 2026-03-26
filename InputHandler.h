#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

#include <string>
#include <vector>
#include "ErrorHandler.h"

// nabrajanje komandi (koristi se u switch/case delu)
enum class CommandType {
    Unknown,
    Echo,
    Prompt,
    Time,
    Date,
    Touch,
    Truncate,
    Rm,
    Wc,
    Tr,
    Head,
    Batch,
    Exit
};

struct CommandMeta {
    bool isArgumented = false;
    bool isOptioned = false;
    bool isInputRedirectable = false;
    bool isOutputRedirectable = false;
    bool isAppendMode = false;
};

// Pomocni elementi koji definisu stanje i potrebe komandi
struct Command {
    std::string rawLine;
    std::string commandName;
    CommandType type = CommandType::Unknown;
    std::string option;
    std::string argument;

    bool inputRedirectUsed = false;
    std::string inputRedirectFile;

    bool outputRedirectUsed = false;
    std::string outputRedirectFile;
    bool appendMode = false;

    std::string tr_argumentTr;
    std::string what;
    std::string with;

    std::vector<std::string> batchLines;  // Za batch i pipeline komande

    // Getter metode
    const std::string& getInputFile() const { return inputRedirectFile; }
    const std::string& getOutputFile() const { return outputRedirectFile; }
    bool isInputRedirected() const { return inputRedirectUsed; }
    bool isOutputRedirected() const { return outputRedirectUsed; }
    bool isAppendMode() const { return appendMode; }
};

class InputHandler {
public:
    // konstruktor
    InputHandler(ErrorHandler& eh) : errorHandler(eh) {}

    CommandType getCommandType(const std::string& cmd) const;
    CommandMeta getMeta(CommandType type) const;

    // pomocne funkcije
    bool validateQuotes(const std::string& s);
    void stripQuotes(std::string& s);
    bool fileExists(const std::string& path) const;

    // funkcije kljucne za rad input handlera
    std::string getFileContent(const std::string& filename) const;
    std::string readMultilineInput(const std::string& prompt);
    Command parseCommandLine(const std::string& inputLine);
    std::vector<Command> parsePipeline(const std::string& inputLine);
    std::vector<Command> getParsedPipeline();
    std::string getInputLine();
    std::string getLine() const { return Line; }
    

private:
    std::string Line;
    ErrorHandler& errorHandler;

    // Parsira redirekcije <, > i >> iz argumenta
    // cleanedArg izlazni argument bez redirekcije
    // vraća true ako je parsiranje uspešno, false ako je greška u sintaksi
    bool parseRedirections(
        const std::string& arg,
        std::string& cleanedArg,
        bool& inputRedirectUsed,
        std::string& inputRedirectFile,
        bool& outputRedirectUsed,
        std::string& outputRedirectFile,
        bool& appendMode
    );

    // pomocne funkcije
    void parseTrArguments(Command& cmd);
    void parseBatchArgument(Command& cmd);
    std::string trim(const std::string& str);
    bool isWhitespace(char c);


};

#endif
