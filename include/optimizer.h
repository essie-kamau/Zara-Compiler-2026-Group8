#pragma once
#include <string>
#include <vector>
#include "tac.h"

// Week 8: TAC optimizations - constant folding, dead code elimination,
// loop-invariant code motion (LICM).
class Optimizer {
public:
    std::vector<TacInstr> optimize(const std::vector<TacInstr>& input);
    std::vector<TacInstr> constantFold(const std::vector<TacInstr>& input);
    std::vector<TacInstr> deadCodeEliminate(const std::vector<TacInstr>& input);
    std::vector<TacInstr> loopInvariantMotion(const std::vector<TacInstr>& input);
};
