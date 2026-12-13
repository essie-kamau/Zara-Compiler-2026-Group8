#include "../include/bottomup_parser.h"
#include <iostream>
#include <cassert>
int main(){
    std::vector<std::pair<std::string,std::string>> trace;
    std::vector<std::string> errs;
    assert(parseExpressionBottomUp("a + b * c", trace, errs));
    assert(parseExpressionBottomUp("(a + b) * c", trace, errs));
    assert(!parseExpressionBottomUp("a + * b", trace, errs));
    assert(!bottomUpConflicts().empty());
    std::cout<<"test_week04_bottomup: PASS\n";
    return 0;
}
