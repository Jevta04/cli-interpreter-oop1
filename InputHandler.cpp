#include "InputHandler.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <fstream>  // za ifstream

// moze bolje resenje u vidu mape, ali bi ceo projekat morao da se razveze da bih zamenio mape sa ovim switch case resenjem
CommandType InputHandler::getCommandType(const std::string& cmd) const {
    if (cmd == "echo") return CommandType::Echo;
    if (cmd == "prompt") return CommandType::Prompt;
    if (cmd == "time") return CommandType::Time;
    if (cmd == "date") return CommandType::Date;
    if (cmd == "touch") return CommandType::Touch;
    if (cmd == "truncate") return CommandType::Truncate;
    if (cmd == "rm") return CommandType::Rm;
    if (cmd == "wc") return CommandType::Wc;
    if (cmd == "tr") return CommandType::Tr;
    if (cmd == "head") return CommandType::Head;
    if (cmd == "batch") return CommandType::Batch;
    if (cmd == "exit") return CommandType::Exit;
    return CommandType::Unknown;
}

CommandMeta InputHandler::getMeta(CommandType type) const {
    CommandMeta meta;
    switch (type) {
    case CommandType::Echo:
        meta.isArgumented = true;
        meta.isInputRedirectable = true;
        meta.isOutputRedirectable = true;
        break;
    case CommandType::Prompt:
        meta.isArgumented = true;
        break;
    case CommandType::Time:
    case CommandType::Date:
        meta.isOutputRedirectable = true;
        break;
    case CommandType::Touch:
    case CommandType::Truncate:
    case CommandType::Rm:
        meta.isArgumented = true;
        break;
    case CommandType::Wc:
        meta.isArgumented = true;
        meta.isOptioned = true;
        meta.isInputRedirectable = true;
        meta.isOutputRedirectable = true;
        break;
    case CommandType::Tr:
        meta.isArgumented = true;
        meta.isInputRedirectable = true;
        meta.isOutputRedirectable = true;
        break;
    case CommandType::Head:
        meta.isArgumented = true;
        meta.isOptioned = true;
        meta.isInputRedirectable = true;
        meta.isOutputRedirectable = true;
        break;
    case CommandType::Batch:
        meta.isArgumented = true;
        meta.isInputRedirectable = true;
        meta.isOutputRedirectable = true;
        break;
    default:
        break;
    }
    return meta;
}

// Pomocne funkcije
std::string InputHandler::trim(const std::string& str) {
    size_t start = 0, end = str.length();
    while (start < end && isWhitespace(str[start])) ++start;
    while (end > start && isWhitespace(str[end - 1])) --end;
    return str.substr(start, end - start);
}

bool InputHandler::isWhitespace(char c) {
    return c == ' ' || c == '\t';
}

bool InputHandler::validateQuotes(const std::string& s) {
    return s.length() >= 2 && s.front() == '"' && s.back() == '"';
}

void InputHandler::stripQuotes(std::string& s) {
    while (s.size() >= 2 && s.front() == '"' && s.back() == '"') {
        s = s.substr(1, s.size() - 2);
    }
}

bool InputHandler::fileExists(const std::string& filename) const {
    std::ifstream file(filename);
    return file.good();
}

std::string InputHandler::getFileContent(const std::string& filename) const {
    std::ifstream file(filename);
    if (!file) {
        errorHandler.handleError("Cannot open file: " + filename, getLine(), filename);
        return "";
    }
    // upis sadrzaja fajla u bafer; bafer sluzi za cuvanje nekog sadrzaja
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

// funkcije za citanje odredjenih oblika inputa i za pojedinacne komande
std::string InputHandler::readMultilineInput(const std::string& prompt) {
    std::cout << prompt; // Ispis prompta korisniku (da smo usli u multiline input

    std::string multilineInput, multiLine; // multilineInput = rezultat, multiLine = privremena linija
    bool firstLine = true;

    while (true) {
        if (!std::getline(std::cin, multiLine)) { // Pokušaj da pročitaš liniju
            std::cin.clear(); // Ako je došlo do greške (npr. EOF), resetuj std::cin
            break;           // Prekini petlju
        }

        if (!firstLine)
            multilineInput += "\n"; // Dodaj novi red između linija
        multilineInput += multiLine; // Dodaj trenutnu liniju u rezultat
        firstLine = false;           // Sledeća linija više nije prva
    }

    return multilineInput; // Vrati sve unesene linije kao jedan string
}

// parsiranje argumenta za tr komandu
void InputHandler::parseTrArguments(Command& cmd) {
    // Skini prazne prostore sa početka i kraja argumenta
    std::string arg = trim(cmd.argument);

    // Lambda funkcija koja deli argumente po razmacima,
    // ali čuva stringove u navodnicima kao jedan deo
    auto splitArgsPreservingQuotes = [](const std::string& s) {
        std::vector<std::string> parts; // Rezultat - delovi argumenta
        std::string current;             // Trenutni deo koji gradimo
        bool inQuotes = false;           // Da li smo unutar navodnika

        for (size_t i = 0; i < s.size(); ++i) {
            char c = s[i];
            if (c == '"') {
                inQuotes = !inQuotes; // Toggle status navodnika
            }
            else if (c == ' ' && !inQuotes) { // Razmak van navodnika deli delove
                if (!current.empty()) {
                    parts.push_back(current);
                    current.clear();
                }
            }
            else {
                current += c; // Dodaj karakter trenutnom delu
            }
        }
        if (!current.empty()) {
            parts.push_back(current); // Dodaj poslednji deo
        }
        return parts;
        };

    // Podeli argument na delove, poštujući navodnike
    std::vector<std::string> parts = splitArgsPreservingQuotes(arg);

    // Ukloni navodnike sa svakog dela
    for (auto& p : parts) {
        stripQuotes(p);
    }

    // -----------------------------
    // Specijalni slučajevi
    // -----------------------------
    // Ako postoji samo jedan prazan string kao argument
    if (parts.size() == 1 && parts[0].empty()) {
        cmd.what = " "; // default "what" za prazno
        // Traži višelinijski unos od korisnika
        cmd.tr_argumentTr = readMultilineInput("Enter multiline input (finish with Ctrl+Z):\n");
        cmd.with = "";
        return;
    }

    // Ako postoji samo jedan argument
    if (parts.size() == 1) {
        cmd.what = parts[0]; // 'what' je taj argument
        // Traži višelinijski unos za 'tr_argumentTr'
        cmd.tr_argumentTr = readMultilineInput("Enter multiline input (finish with Ctrl+Z):\n");
        cmd.with = ""; // 'with' ostaje prazan
    }
    // Ako postoje dva ili više argumenata
    else if (parts.size() >= 2) {
        // Ako prvi argument postoji kao fajl, učitaj sadržaj fajla
        if (fileExists(parts[0])) {
            cmd.tr_argumentTr = getFileContent(parts[0]);
            if (cmd.tr_argumentTr.empty()) { // Ako je fajl prazan
                cmd.what = "";
                cmd.with = "";
                return;
            }
        }
        else {
            cmd.tr_argumentTr = parts[0]; // Prvi argument je običan string
        }
        cmd.what = parts[1];                    // Drugi argument je 'what'
        cmd.with = (parts.size() > 2) ? parts[2] : ""; // Treći argument je 'with' ako postoji
    }
    // Ako nema argumenata
    else {
        cmd.tr_argumentTr = "";
        cmd.what = "";
        cmd.with = "";
    }
}

void InputHandler::parseBatchArgument(Command& cmd) {
    // Napravi string stream od argumenta komande
    // Tako možemo čitati liniju po liniju
    std::istringstream iss(cmd.argument);
    std::string line;

    // Petlja čita liniju po liniju iz argumenta
    while (std::getline(iss, line)) {
        line = trim(line); // Skini prazne prostore sa početka i kraja linije

        // Ako linija nije prazna, dodaj je u batchLines
        if (!line.empty())
            cmd.batchLines.push_back(line);
    }
}

bool InputHandler::parseRedirections(const std::string& arg, std::string& cleanedArg, bool& inputRedirectUsed, std::string& inputRedirectFile, bool& outputRedirectUsed, std::string& outputRedirectFile, bool& appendMode)
{
    cleanedArg.clear();
    inputRedirectUsed = false;
    outputRedirectUsed = false;
    appendMode = false;

    size_t pos = 0;
    while (pos < arg.size()) {
        // Tražimo poziciju naredne redirekcije (< ili >)
        size_t nextInput = arg.find('<', pos);
        size_t nextOutput = arg.find('>', pos);

        size_t nextRedirPos;
        char redirType = 0;

        // Odredi koja je najbliža redirekcija
        if (nextInput != std::string::npos && (nextInput < nextOutput || nextOutput == std::string::npos)) {
            nextRedirPos = nextInput;
            redirType = '<';
        }
        else if (nextOutput != std::string::npos) {
            nextRedirPos = nextOutput;
            redirType = '>';
        }
        else {
            // Nema više redirekcija, dodaj ostatak stringa i izađi
            cleanedArg += arg.substr(pos);
            break;
        }

        // Dodaj deo stringa pre redirekcije u cleanedArg
        cleanedArg += arg.substr(pos, nextRedirPos - pos);

        // Parsiraj redirekciju
        if (redirType == '<') {
            // < input redirection
            size_t fileStart = nextRedirPos + 1;
            // preskoci whitespace
            while (fileStart < arg.size() && isspace(arg[fileStart])) fileStart++;

            size_t fileEnd = fileStart;
            while (fileEnd < arg.size() && !isspace(arg[fileEnd]) && arg[fileEnd] != '<' && arg[fileEnd] != '>') fileEnd++;

            if (fileStart == fileEnd) {
                // nema fajla posle <
                return false; // greška ili možeš prijaviti error
            }

            inputRedirectFile = arg.substr(fileStart, fileEnd - fileStart);
            inputRedirectUsed = true;
            pos = fileEnd;
        }
        else if (redirType == '>') {
            // > ili >> output redirection
            bool isAppend = false;
            size_t fileStart = nextRedirPos + 1;

            // Proveri da li je >>
            if (fileStart < arg.size() && arg[fileStart] == '>') {
                isAppend = true;
                fileStart++;
            }

            // preskoci whitespace
            while (fileStart < arg.size() && isspace(arg[fileStart])) fileStart++;

            size_t fileEnd = fileStart;
            while (fileEnd < arg.size() && !isspace(arg[fileEnd]) && arg[fileEnd] != '<' && arg[fileEnd] != '>') fileEnd++;

            if (fileStart == fileEnd) {
                // nema fajla posle >
                return false;
            }

            outputRedirectFile = arg.substr(fileStart, fileEnd - fileStart);
            outputRedirectUsed = true;
            appendMode = isAppend;
            pos = fileEnd;
        }
    }

    // trim cleanedArg
    size_t first = cleanedArg.find_first_not_of(" \t\n\r");
    size_t last = cleanedArg.find_last_not_of(" \t\n\r");
    if (first == std::string::npos) {
        cleanedArg = "";
    }
    else {
        cleanedArg = cleanedArg.substr(first, last - first + 1);
    }

    return true;
}

// parsiranje cevovoda na osnovu znaka |
std::vector<Command> InputHandler::parsePipeline(const std::string& inputLine) {
    std::vector<Command> commands;
    size_t pos = 0;
    size_t length = inputLine.length();

    while (pos < length) {
        size_t pipePos = inputLine.find('|', pos);
        std::string segment;

        if (pipePos == std::string::npos) {
            segment = inputLine.substr(pos);
            pos = length;
        }
        else {
            segment = inputLine.substr(pos, pipePos - pos);
            pos = pipePos + 1;
        }

        segment = trim(segment);
        if (!segment.empty()) {
            Command cmd = parseCommandLine(segment);
            if (cmd.type == CommandType::Unknown) {
                errorHandler.handleError("Invalid command in pipeline: " + segment, getLine(), segment);
                commands.clear();
                return commands;
            }
            commands.push_back(cmd);
        }
    }

    return commands;
}

std::vector<Command> InputHandler::getParsedPipeline() {
    std::string line = getInputLine();
    if (line.empty()) {
        return {};
    }
    return parsePipeline(line);
}

// Uzima tekst koji korisnik unese
std::string InputHandler::getInputLine() {
    std::string line;
    if (!std::getline(std::cin, line))
        return "";

    line = trim(line);
    size_t pos = line.find(' ');
    std::string commandName = (pos == std::string::npos) ? line : line.substr(0, pos);

    CommandType cmdType = getCommandType(commandName);
    CommandMeta meta = getMeta(cmdType);

    if (meta.isArgumented) {
        std::string argument = (pos == std::string::npos) ? "" : trim(line.substr(pos + 1));

        if (cmdType == CommandType::Head || cmdType == CommandType::Wc) {
            size_t spacePos = argument.find(' ');
            std::string restArg = (spacePos == std::string::npos) ? "" : trim(argument.substr(spacePos + 1));

            if (restArg.empty()) {
                std::string multilineInput = readMultilineInput("Enter multiline input (finish with Ctrl+Z):\n");
                Line = commandName + " " + argument.substr(0, spacePos) + " " + multilineInput;
                return Line;
            }
        }
        else {
            if (argument.empty()) {
                std::string multilineInput = readMultilineInput("Enter multiline input (finish with Ctrl+Z):\n");
                Line = commandName + " " + multilineInput;
                return Line;
            }
        }
    }

    Line = line;
    return line;
}

Command InputHandler::parseCommandLine(const std::string& inputLine) {
    Command cmd;
    cmd.rawLine = inputLine;
    if (inputLine.empty()) return cmd;

    // ako imamo ___komanda
    size_t pos = 0;
    while (pos < inputLine.size() && isWhitespace(inputLine[pos])) ++pos;

    // duzina komande krece da se racuna nakon space-ova
    size_t startCmd = pos;
    while (pos < inputLine.size() && !isWhitespace(inputLine[pos])) ++pos;

    // ako je nakon spaceova duzina komande = 0 
    if (startCmd == pos) return cmd;

    // uzimanje komande
    cmd.commandName = inputLine.substr(startCmd, pos - startCmd);
    cmd.type = getCommandType(cmd.commandName);
    if (cmd.type == CommandType::Unknown) return cmd;

    CommandMeta meta = getMeta(cmd.type);
    while (pos < inputLine.size() && isWhitespace(inputLine[pos])) ++pos;

    // za proveru opcije
    if (meta.isOptioned && pos < inputLine.size() && inputLine[pos] == '-') {
        size_t startOpt = pos;
        while (pos < inputLine.size() && !isWhitespace(inputLine[pos])) ++pos;
        cmd.option = inputLine.substr(startOpt, pos - startOpt);
        while (pos < inputLine.size() && isWhitespace(inputLine[pos])) ++pos;
    }
    else if (!meta.isOptioned && pos < inputLine.size() && inputLine[pos] == '-') {
        errorHandler.handleError("Command '" + cmd.commandName + "' does not accept options.", getLine(), "-");
        return Command();
    }

    std::string argument = (pos < inputLine.size()) ? inputLine.substr(pos) : "";
    argument = trim(argument);

    // Sačuvaj original za validaciju argumenata
    std::string rawArgumentBeforeRedirection = argument;

    // Parsiranje redirekcija i provera uspesnosti redirekcije
    std::string cleanedArgument;
    bool inputUsed = false;
    std::string inputFile;
    bool outputUsed = false;
    std::string outputFile;
    bool appendMode = false;

    if (!parseRedirections(argument, cleanedArgument, inputUsed, inputFile, outputUsed, outputFile, appendMode)) {
        errorHandler.handleError("Error parsing redirection syntax.", getLine(), argument);
        return Command();
    }

    cmd.argument = cleanedArgument;
    cmd.inputRedirectUsed = inputUsed;
    cmd.inputRedirectFile = inputFile;
    cmd.outputRedirectUsed = outputUsed;
    cmd.outputRedirectFile = outputFile;
    cmd.appendMode = appendMode;

    // Validacija argumenata (nakon uklanjanja redirekcije)
    if (!meta.isArgumented && !cmd.argument.empty()) {
        errorHandler.handleError("Command '" + cmd.commandName + "' does not accept arguments.", getLine(), rawArgumentBeforeRedirection);
        return Command();
    }

    // učitaj sadržaj fajla ako postoji i nije komanda koja zahteva samo ime fajla
    if (cmd.type != CommandType::Touch && cmd.type != CommandType::Truncate && cmd.type != CommandType::Rm) {
        if (!cmd.argument.empty() && fileExists(cmd.argument)) {
            cmd.argument = getFileContent(cmd.argument);
        }
    }
    // poseban parse za dve komande
    if (cmd.type == CommandType::Tr) {
        parseTrArguments(cmd);
    }

    if (cmd.type == CommandType::Batch) {
        parseBatchArgument(cmd);
    }

    return cmd;
}
