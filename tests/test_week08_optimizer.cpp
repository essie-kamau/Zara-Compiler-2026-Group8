#include "../include/optimizer.h"
#include <iostream>
#include <cassert>
static TacInstr mk(const std::string& op, const std::string& a1, const std::string& a2, const std::string& res){
    TacInstr t; t.op=op; t.arg1=a1; t.arg2=a2; t.result=res; return t;
}
int main(){
    Optimizer opt;
    // Constant folding + propagation: x = 2 + 3 * 4  ->  x = 14
    {
        auto ast=parseSource("Integer x = 2 + 3 * 4;");
        TacGenerator gen; auto tac=gen.generate(ast);
        auto out=opt.constantFold(tac);
        bool ok=false;
        for(size_t i=0;i<out.size();i++) if(out[i].result=="x" && out[i].op=="=" && out[i].arg1=="14") ok=true;
        assert(ok);
    }
    // Dead code elimination: temp never used is removed, used temp kept
    {
        std::vector<TacInstr> v;
        v.push_back(mk("+","2","3","t1"));
        v.push_back(mk("*","t1","4","t2"));
        v.push_back(mk("=","t2","","x"));
        v.push_back(mk("+","99","1","t9"));
        v.push_back(mk("print","x","",""));
        auto out=opt.deadCodeEliminate(opt.constantFold(v));
        for(size_t i=0;i<out.size();i++) assert(out[i].result!="t9");
        bool has=false;
        for(size_t i=0;i<out.size();i++) if(out[i].result=="x") has=true;
        assert(has);
    }
    // LICM: invariant p = a * b inside loop moves before loop label
    {
        auto ast=parseSource("Integer a = 2; Integer b = 3; Integer i = 0; Integer s = 0; while (i < 10) { Integer p = a * b; s = s + p; i = i + 1; }");
        TacGenerator gen; auto tac=gen.generate(ast);
        auto out=opt.loopInvariantMotion(tac);
        int labelIdx=-1, pIdx=-1;
        for(size_t i=0;i<out.size();i++){
            if(out[i].op=="label" && labelIdx<0) labelIdx=(int)i;
            if(out[i].result=="p") pIdx=(int)i;
        }
        assert(labelIdx>=0 && pIdx>=0 && pIdx<labelIdx);
    }
    // Full pipeline keeps print of folded constant observable
    {
        auto ast=parseSource("Integer x = 2 + 3; print(x);");
        TacGenerator gen; auto tac=gen.generate(ast);
        auto out=opt.optimize(tac);
        bool hasPrint=false;
        for(size_t i=0;i<out.size();i++) if(out[i].op=="print") hasPrint=true;
        assert(hasPrint);
    }
    std::cout<<"test_week08_optimizer: PASS\n";
    return 0;
}
