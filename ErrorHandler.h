#ifndef ERROR_HANDLER_H
#define ERROR_HANDLER_H

#include <string>

class ErrorHandler {
public:
    void handleError(const std::string& message, const std::string& line, const std::string& highlightPart);
};

#endif // ERROR_HANDLER_H
