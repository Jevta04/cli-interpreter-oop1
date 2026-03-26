#include "ErrorHandler.h"
#include <iostream>

void ErrorHandler::handleError(const std::string& message, const std::string& line, const std::string& highlightPart) {
    // ispis poruke greske
    std::cerr << "Error - " << message << std::endl;
    // ispis sadrzaja komandne linije
    std::cerr << line << std::endl;

    // ispis ^ ispod komandne linije koji oznacavaju deo koji je pogresan
    size_t pos = line.find(highlightPart);
    size_t len = highlightPart.size();

    for (size_t i = 0; i < line.size(); ++i) {
        if (pos != std::string::npos && i >= pos && i < pos + len)
            std::cerr << "^";
        else
            std::cerr << " ";
    }
    std::cerr << std::endl;
}
