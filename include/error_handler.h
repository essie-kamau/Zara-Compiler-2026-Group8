#pragma once
#include <string>
#include <vector>

// Week 11: Unified error handling and recovery.
// Runs lexer -> parser (panic-mode recovery) -> semantic analysis on
// a source string and collects every diagnostic instead of stopping
// at the first error. Diagnostics carry phase, optional line/column,
// and a formatted report.
struct Diagnostic {
    std::string severity; // "ERROR" or "WARNING"
    std::string phase;    // "Lexical", "Syntax", "Semantic"
    std::string message;
    int line;             // -1 when unknown
    int column;           // -1 when unknown
    std::string toString() const;
};

class ErrorHandler {
public:
    std::vector<Diagnostic> collect(const std::string& source);
    const std::vector<Diagnostic>& diagnostics() const { return diagnostics_; }
    bool hasErrors() const;
    int count(const std::string& phase) const;
    std::string report() const;
    void add(const std::string& phase, const std::string& message, int line = -1, int column = -1, const std::string& severity = "ERROR");
private:
    std::vector<Diagnostic> diagnostics_;
    void parsePosition(const std::string& msg, int& line, int& column);
};
