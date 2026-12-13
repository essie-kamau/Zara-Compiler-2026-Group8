// Demonstration: Week 4 Bottom-Up Parsing - shift-reduce with trace and conflicts
#include "../include/bottomup_parser.h"
#include <iostream>

int main(){
    std::cout<<"=== Week 4 Demonstration: Bottom-Up (Shift-Reduce) Parser ===\n";
    for(const char* expr : {"a + b * c", "(a + b) * c", "x - y / z"}){
        std::vector<std::pair<std::string,std::string>> trace;
        std::vector<std::string> errs;
        bool ok=parseExpressionBottomUp(expr, trace, errs);
        std::cout<<"Expression: "<<expr<<" -> "<<(ok?"ACCEPTED":"REJECTED")<<"\n";
        for(auto& step: trace) std::cout<<"  ["<<step.first<<"] "<<step.second<<"\n";
        std::cout<<"\n";
    }
    std::cout<<"Parsing conflicts:\n";
    for(auto& c : bottomUpConflicts()) std::cout<<"  - "<<c<<"\n";
    std::cout<<"\nAmbiguity resolution: dangling-else resolved by shifting; operator precedence/associativity resolves expression ambiguity.\n";
    return 0;
}
