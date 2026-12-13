CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -Iinclude

SRCS = src/lexer.cpp src/symbol_table.cpp src/parser.cpp src/bottomup_parser.cpp src/semantic.cpp src/sdt.cpp src/tac.cpp src/optimizer.cpp src/oop.cpp src/codegen.cpp src/error_handler.cpp src/interpreter.cpp
OBJS = $(SRCS:.cpp=.o)

all: zara_compiler

zara_compiler: $(OBJS) src/main.o
	$(CXX) $(CXXFLAGS) $^ -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

tests: test_week01 test_week02 test_week03 test_week04 test_week05 test_week06 test_week07 test_week08 test_week09 test_week10 test_week11 test_interpreter

test_week01: tests/test_week01_symbol_table.cpp $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o a_out && ./a_out
test_week02: tests/test_week02_lexer.cpp $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o a_out && ./a_out
test_week03: tests/test_week03_parser.cpp $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o a_out && ./a_out
test_week04: tests/test_week04_bottomup.cpp $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o a_out && ./a_out
test_week05: tests/test_week05_semantic.cpp $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o a_out && ./a_out
test_week06: tests/test_week06_sdt.cpp $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o a_out && ./a_out
test_week07: tests/test_week07_tac.cpp $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o a_out && ./a_out
test_week08: tests/test_week08_optimizer.cpp $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o a_out && ./a_out
test_week09: tests/test_week09_oop.cpp $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o a_out && ./a_out
test_week10: tests/test_week10_codegen.cpp $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o a_out && ./a_out
test_week11: tests/test_week11_errors.cpp $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o a_out && ./a_out
test_interpreter: tests/test_interpreter.cpp $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o a_out && ./a_out

clean:
	rm -f $(OBJS) src/*.o *.o zara_compiler a_out
	rm -rf build
