#pragma once
#include <string>
#include <vector>
#include <map>
#include "tac.h"

// Week 10: Machine code generation.
// Lowers (optionally optimized) TAC to x86-64 assembly text (Intel
// syntax). Naive register allocation: variables/temporaries get a
// register (rax..r9) in order of first appearance, further names
// spill to stack slots [rbp-N]. This is a teaching backend: correct
// instruction selection and control flow, not a full assembler.
class MachineCodeGenerator {
public:
    std::vector<std::string> generate(const std::vector<TacInstr>& tac);
private:
    std::vector<std::string> code_;
    std::map<std::string,std::string> regOf_;
    std::map<std::string,int> slotOf_;
    int nextReg_ = 0;
    int nextSlot_ = 0;
    int labelCounter_ = 0;
    static const char* regs_[];
    std::string operand(const std::string& nameOrImm);
    std::string dest(const std::string& name);
    bool isNumber(const std::string& s);
    void emit(const std::string& line);
    void binary(const TacInstr& t);
    void compare(const TacInstr& t);
};
