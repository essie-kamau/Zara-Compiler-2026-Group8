
#include "../include/parser.h"
#include <iostream>
#include <cassert>

bool accepts(const std::string& source) {
    try {
        parseSource(source);
        return true;
    } catch (...) {
        return false;
    }
}

bool rejects(const std::string& source) {
    return !accepts(source);
}

int main() {
    // 1. Variable declaration
    assert(accepts("Integer x = 10;"));

    // 2. Function declaration and parameters
    assert(accepts(
        "function add(Integer a, Integer b) -> Integer { "
        "return a + b; }"
    ));

    // 3. Function call and arithmetic expressions
    assert(accepts(
        "Integer result = add(2, 3 * 4);"
    ));

    // 4. If statement
    assert(accepts(
        "if (x > 0) { print(x); }"
    ));

    // 5. If-else statement
    assert(accepts(
        "if (x > 0) { print(x); } "
        "else { print(0); }"
    ));

    // 6. For loop
    assert(accepts(
        "for (Integer i = 0; i < 5; i = i + 1) "
        "{ print(i); }"
    ));

    // 7. While loop
    assert(accepts(
        "while (x > 0) { x = x - 1; }"
    ));

    // 8. Do-while loop
    assert(accepts(
        "do { x = x + 1; } while (x < 5);"
    ));

    // 9. Expression precedence
    assert(accepts(
        "Integer result = (2 + 3) * 4 - 5 / 1;"
    ));

    // 10. Invalid variable declaration
    assert(rejects("Integer x = ;"));

    // 11. Invalid conditional expression
    assert(rejects(
        "if (x > ) { print(x); }"
    ));

    // 12. Invalid function declaration
    assert(rejects(
        "function add(Integer a) -> { return a; }"
    ));

    std::cout << "test_week03_parser: PASS\n";

    return 0;
}
