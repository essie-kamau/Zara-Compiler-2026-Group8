# Week 2 Demonstration - Lexical Analyzer

## Objective (PDF)
Develop a lexical analyzer for Zara using regular expressions. Identify keywords, operators, data types, identifiers, literals. Demonstrate correct token recognition and lexical error detection.

## Files
- Implementation: `include/token.h`, `include/lexer.h`, `src/lexer.cpp`
- Example program: `examples/week02_lexical.zara`
- Demonstration: `demonstrations/demonstrate_week02_lexical_analyzer.cpp`
- Tests: `tests/test_week02_lexer.cpp`

## How to run
```bash
g++ -std=c++11 -Iinclude demonstrations/demonstrate_week02_lexical_analyzer.cpp src/lexer.cpp src/symbol_table.cpp src/parser.cpp src/bottomup_parser.cpp src/semantic.cpp -o demo02 && ./demo02
```

## What the demonstration shows
1. Lexes `examples/week02_lexical.zara` and prints every token as `TYPE 'value' at line:col`.
2. Categories covered: DATATYPE (Integer/Float/String/Array/Stack), IDENTIFIER, INTEGER_LITERAL, FLOAT_LITERAL, STRING_LITERAL, KEYWORD (if/else/for/do/while/function/class/inherits/method/return/print), operators (=, +, -, *, /, >, ==, ->), delimiters (() {} [] ; ,).
3. Skips whitespace and `//` comments.
4. Error detection: lexes `Integer x = 10 @;` and reports `Lexical error at 1:15: unexpected character '@'`.

## Expected output lines
```
=== Week 2 Demonstration: Lexical Analyzer ===
Tokens from examples/week02_lexical.zara:
  DATATYPE 'Integer' at 2:1
  IDENTIFIER 'x' at 2:9
  ...
Errors: none

Testing lexical error detection on: Integer x = 10 @;
  Lexical error at 1:15: unexpected character '@'
```

## Key concepts to explain in video
- Longest-match / priority: `==` before `=`, `->` before `-`, float before int, keyword/datatype lookup after identifier scan.
- Position tracking (line/column) for error messages.

## Improvements implemented
- `std::regex` validation for integer/float/string/char literals.
- New tokens: `!=` (NEQ), `<` (LT), `<=` (LTE), `>=` (GTE), `.` (DOT), char literals `'a'`.
- Block comments `/* ... */` skipped; unterminated string/char/block-comment reported as lexical errors with position.
- `new` keyword added for object creation (Week 3/5).
