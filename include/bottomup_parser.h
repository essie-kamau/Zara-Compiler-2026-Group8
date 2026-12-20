#pragma once
#include <string>
#include <vector>
#include <utility>
#include "token.h"

class BottomUpParser {
public:
    bool parse(const std::vector<Token>& tokens);
    const std::vector<std::pair<std::string,std::string>>& trace() const { return trace_; }
private:
    std::vector<std::pair<std::string,std::string>> trace_;
    bool reduce(std::vector<Token>& values, std::vector<Token>& ops);
};

std::vector<std::string> bottomUpConflicts();
bool parseExpressionBottomUp(const std::string& source, std::vector<std::pair<std::string,std::string>>& traceOut, std::vector<std::string>& errorsOut);
bool validateStatementTokens(const std::vector<Token>& tokens, std::vector<std::string>& errorsOut);
