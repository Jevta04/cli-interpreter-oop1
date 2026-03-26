#include "Commands.h"   // Deklaracija klase Commands
#include <iostream>     // std::cout, std::cerr
#include <fstream>      // std::ifstream, std::ofstream
#include <sstream>      // stringstream, ostringstream, istringstream
#include <ctime>        // time, tm, localtime_s
#include <cstdio>       // remove()
#include <algorithm>    // all_of, isdigit

void Commands::execute(const Command& cmd) {
    CommandMeta meta = inputHandler.getMeta(cmd.type);

    // Validacije
    if (!meta.isArgumented && !cmd.argument.empty()) {
        errorHandler.handleError("Command '" + cmd.commandName + "' does not accept arguments.", inputHandler.getLine(), cmd.argument);
        return;
    }

    if (!meta.isOptioned && !cmd.option.empty()) {
        errorHandler.handleError("Command '" + cmd.commandName + "' does not accept options.", inputHandler.getLine(), cmd.option);
        return;
    }

    if (!meta.isInputRedirectable && cmd.inputRedirectUsed) {
        errorHandler.handleError("Command '" + cmd.commandName + "' does not support input redirection.", inputHandler.getLine(), "");
        return;
    }

    if (!meta.isOutputRedirectable && cmd.outputRedirectUsed) {
        errorHandler.handleError("Command '" + cmd.commandName + "' does not support output redirection.", inputHandler.getLine(), "");
        return;
    }

    // Izvrši komandu
    switch (cmd.type) {
    case CommandType::Echo: echo(cmd.argument); break;
    case CommandType::Time: time(); break;
    case CommandType::Date: date(); break;
    case CommandType::Touch: touch(cmd.argument); break;
    case CommandType::Wc: wc(cmd.option, cmd.argument); break;
    case CommandType::Truncate: truncate(cmd.argument); break;
    case CommandType::Rm: rm(cmd.argument); break;
    case CommandType::Tr: tr(cmd.tr_argumentTr, cmd.what, cmd.with); break;
    case CommandType::Head: head(cmd.option, cmd.argument); break;
    case CommandType::Batch: batch(cmd.batchLines); break;
    case CommandType::Prompt: prompt(cmd.argument); break;
    case CommandType::Exit: exit(); break;
    default:
        errorHandler.handleError("Unknown command: " + cmd.commandName, inputHandler.getLine(), cmd.commandName);
        break;
    }
}

void Commands::executePipeline(const std::vector<Command>& commands) {
    std::string lastOutput; // Čuva izlaz prethodne komande, koji se prosleđuje sledećoj komandi u pipeline-u

    for (size_t i = 0; i < commands.size(); ++i) {
        Command current = commands[i]; // Uzmi trenutnu komandu iz pipeline-a

        // Ako je prva komanda i ima input redirekciju (< fajl)
        if (i == 0 && current.inputRedirectUsed) {
            std::ifstream inFile(current.inputRedirectFile); // Otvori fajl za čitanje
            if (!inFile) {
                errorHandler.handleError("Cannot open input file: " + current.inputRedirectFile,
                    inputHandler.getLine(), current.inputRedirectFile);
                return;
            }

            std::stringstream bufferIn; // stringstream je klasa iz <sstream> biblioteke
            bufferIn << inFile.rdbuf(); // Učitaj ceo sadržaj fajla u stringstream

            // Ako je komanda tr, batch ili obična komanda, koristi sadržaj fajla na odgovarajući način
            if (current.type == CommandType::Tr) {
                current.with = current.what;
                current.what = current.tr_argumentTr;
                current.tr_argumentTr = bufferIn.str(); // Uzmi ceo string iz stringstream-a
            }
            else if (current.type == CommandType::Batch) {
                std::istringstream iss(bufferIn.str());
                std::string line;
                while (std::getline(iss, line)) {
                    current.batchLines.push_back(line); // Razdeli sadržaj na linije
                }
            }
            else {
                current.argument = bufferIn.str(); // Obična komanda dobija sadržaj fajla kao argument
            }
        }

        // Za ostale komande u pipeline-u koristi izlaz prethodne komande kao ulaz
        if (i > 0) {
            if (current.type == CommandType::Tr) {
                current.with = current.what;
                current.what = current.tr_argumentTr;
                current.tr_argumentTr = lastOutput; // Prosledi izlaz prethodne komande
            }
            else if (current.type == CommandType::Batch) {
                std::istringstream iss(lastOutput);
                std::string line;
                while (std::getline(iss, line)) {
                    current.batchLines.push_back(line); // Razdeli na linije i prosledi Batch komandi
                }
            }
            else {
                current.argument = lastOutput; // Obična komanda dobija ceo string prethodnog izlaza
            }
        }

        // Presretanje cout-a: sve što komanda ispiše na std::cout ide u buffer
        std::ostringstream buffer; // ostringstream je string-based output stream iz <sstream>
        std::streambuf* oldCoutBuf = std::cout.rdbuf(buffer.rdbuf());
        // .rdbuf() menja izlazni buffer cout-a da bude stringstream umesto terminala

        execute(current); // Izvrsi pojedinacnu komandu

        // Vrati cout na originalni buffer (terminal)
        std::cout.rdbuf(oldCoutBuf);

        lastOutput = buffer.str(); // Uzmi string iz buffer-a (sve što je komanda ispisala)

        // Ako je output redirekcija (>, >>) upiši u fajl, inače samo ispisi poslednju komandu u terminal
        if (current.outputRedirectUsed) {
            writeToFile(current.outputRedirectFile, lastOutput, current.appendMode);
        }
        else {
            if (i == commands.size() - 1) {
                std::cout << lastOutput;
            }
        }
    }
}

void Commands::echo(const std::string& arg) {
    std::string unquotedArg = arg;        // napravi kopiju
    inputHandler.stripQuotes(unquotedArg); // skini navodnike sa kopije
    std::cout << unquotedArg << std::endl;
}

void Commands::prompt(const std::string& argument) {
    std::string arg = argument; // Ako argument počinje i završava se sa navodnikom, ukloni ih 
    if (arg.length() >= 2 && arg.front() == '"' && arg.back() == '"'){
        inputHandler.stripQuotes(arg);
    } 
    newPrompt = arg;
    isPrompted = true;
}

void Commands::time() {
    std::time_t now = std::time(nullptr);
    std::tm localTimeStruct; // std::tm - vreme i datum u komponentama
    localtime_s(&localTimeStruct, &now);
    std::cout << localTimeStruct.tm_hour << ":" << localTimeStruct.tm_min << ":" << localTimeStruct.tm_sec << std::endl;
}

void Commands::date() {
    std::time_t now = std::time(nullptr);
    std::tm localTimeStruct;
    localtime_s(&localTimeStruct, &now);
    std::cout << localTimeStruct.tm_mday << "." << (localTimeStruct.tm_mon + 1) << "." << (localTimeStruct.tm_year + 1900) << "." << std::endl;
}

void Commands::touch(const std::string& filename) {
    if (filename.empty()) {
        errorHandler.handleError("Filename cannot be empty.", inputHandler.getLine(), "");
        return;
    }

    std::ifstream infile(filename);
    if (infile.is_open()) {
        errorHandler.handleError("File already exists: " + filename, inputHandler.getLine(), filename);
        return;
    }
    // kreiranje fajla
    std::ofstream outfile(filename);
    if (!outfile) {
        errorHandler.handleError("Error creating file: " + filename, inputHandler.getLine(), filename);
    }
}


void Commands::truncate(const std::string& filename) {
    if (filename.empty()) {
        errorHandler.handleError("Filename cannot be empty.", inputHandler.getLine(), "");
        return;
    }

    std::ifstream infile(filename);
    if (!infile.good()) {
        errorHandler.handleError("File not found: " + filename, inputHandler.getLine(), filename);
        return;
    }

    std::ofstream outfile(filename, std::ios::trunc);
    if (!outfile) {
        errorHandler.handleError("Error truncating file: " + filename, inputHandler.getLine(), filename);
    }
    outfile.close();
}

void Commands::rm(const std::string& filename) {
    if (filename.empty()) {
        errorHandler.handleError("Filename cannot be empty.", inputHandler.getLine(), "");
        return;
    }

    if (std::remove(filename.c_str()) == 0) {
        std::cout << "File removed: " << filename << std::endl;
    }
    else {
        errorHandler.handleError("Error removing file: " + filename, inputHandler.getLine(), filename);
    }
}

void Commands::wc(const std::string& opt, const std::string& args) {
    if (opt.empty()) {
        errorHandler.handleError("wc command requires an option or argument.", inputHandler.getLine(), "");
        return;
    }

    if (opt != "-c" && opt != "-w") {
        errorHandler.handleError("Invalid option for wc: " + opt + ". Options for wc are: -w and -c.", inputHandler.getLine(), opt);
        return;
    }

    // Izvlačenje argumenta između navodnika ako ih ima
    std::string trimmedArgs = args;
    size_t firstQuote = args.find('"');
    size_t lastQuote = args.rfind('"');
    if (firstQuote != std::string::npos && lastQuote != std::string::npos && lastQuote > firstQuote) {
        trimmedArgs = args.substr(firstQuote + 1, lastQuote - firstQuote - 1);
    }

    if (opt == "-c") {
        int charCount = 0;
        for (char c : trimmedArgs) {
            if (c != '\n') {
                charCount++;
            }
        }
        std::cout << charCount << std::endl;
    }
    else if (opt == "-w") {
        int wordCount = 0;
        std::istringstream stream(trimmedArgs);
        std::string word;
        while (stream >> word) {
            wordCount++;
        }
        std::cout << wordCount << std::endl;
    }
}

void Commands::tr(const std::string& arg, const std::string& what, const std::string& with) {
    if (what.empty()) {
        errorHandler.handleError("Invalid or missing 'what' in tr command.", inputHandler.getLine(), what);
        return;
    }

    std::string result = arg;
    size_t pos = 0;
    while ((pos = result.find(what)) != std::string::npos) {
        result.replace(pos, what.length(), with);
    }
    std::cout << result << std::endl;
}

void Commands::head(const std::string& option, const std::string& args) {
    // provera odgovarajuce opcije
    if (option.empty() || option.size() < 3 || option.substr(0, 2) != "-n") {
        errorHandler.handleError("Option '-n<count>' is required for head command.", inputHandler.getLine(), option);
        return;
    }
    // broj linija
    std::string linesNumber = option.substr(2);
    if (linesNumber.empty() || linesNumber.size() > 5 || !std::all_of(linesNumber.begin(), linesNumber.end(), ::isdigit)) {
        errorHandler.handleError("Invalid count in option '-n<count>' for head command.", inputHandler.getLine(), option);
        return;
    }
    // pretvaranje broja linija u integer, provera za >0
    int count = std::stoi(linesNumber);
    if (count <= 0) {
        errorHandler.handleError("Count must be positive in head command.", inputHandler.getLine(), option);
        return;
    }

    // ispis odgovarajuceg broja linija
    std::istringstream stream(args);
    std::string line;
    int currentLine = 0;
    while (currentLine < count && std::getline(stream, line)) {
        std::cout << line << std::endl;
        currentLine++;
    }
}

void Commands::batch(const std::vector<std::string>& lines) {
    for (const auto& line : lines) {                 // Prolazi kroz svaku liniju iz batch-a
        try {
            std::vector<Command> pipeline = inputHandler.parsePipeline(line);
            // Pretvara liniju u "pipeline" komandi, tj. niz Command objekata
            if (!pipeline.empty()) {
                executePipeline(pipeline);           // Ako pipeline nije prazan, izvrši sve komande u nizu
            }
        }
        catch (const std::exception& e) {
            std::cerr << "Batch command error: " << e.what() << std::endl;
            // Ako se desi neka greška prilikom parsiranja ili izvršavanja, prijavi je na stderr
        }
    }
}

void Commands::exit() {
    std::cout << "Exiting..." << std::endl;
    shouldExit = true;
}


void Commands::writeToFile(const std::string& fileName, const std::string& content, bool append) {
    std::ofstream outFile;

    // if za mod koji se koristi u redirekciji
    if (append) {
        outFile.open(fileName, std::ios::out | std::ios::app);
    }
    else {
        outFile.open(fileName, std::ios::out | std::ios::trunc);
    }

    if (!outFile) {
        errorHandler.handleError("Cannot open file: " + fileName, inputHandler.getLine(), fileName);
        return;
    }
    // upis u fajl i zatvaranje fajla
    outFile << content;
    outFile.close();
}