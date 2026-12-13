#include "optimizer.h"
#include <sstream>
#include <set>
#include <map>
#include <cstdlib>
#include <cmath>

static bool isNumber(const std::string& s, double& out){
    if(s.empty()) return false;
    char* end=NULL;
    out=std::strtod(s.c_str(), &end);
    return end && *end=='\0';
}
static std::string fmt(double v){
    double r=std::round(v);
    if(std::fabs(v-r)<1e-9) return std::to_string((long long)r);
    std::ostringstream oss; oss<<v; return oss.str();
}
static bool isTemp(const std::string& s){
    if(s.size()<2 || s[0]!='t') return false;
    for(size_t i=1;i<s.size();i++) if(!isdigit((unsigned char)s[i])) return false;
    return true;
}
static bool isPure(const std::string& op){
    return op=="="||op=="+"||op=="-"||op=="*"||op=="/"||op==">"||op=="<"||op==">="||op=="<="||op=="=="||op=="!="||op=="index"||op=="member";
}

std::vector<TacInstr> Optimizer::constantFold(const std::vector<TacInstr>& input){
    std::vector<TacInstr> out;
    std::map<std::string,std::string> consts;
    for(size_t i=0;i<input.size();i++){
        TacInstr t=input[i];
        if(t.op=="label") consts.clear(); // constants are not valid across a jump target (e.g. loop header)
        std::map<std::string,std::string>::iterator it;
        it=consts.find(t.arg1); if(it!=consts.end()) t.arg1=it->second;
        it=consts.find(t.arg2); if(it!=consts.end()) t.arg2=it->second;
        double a=0,b=0;
        bool folded=false; double v=0;
        if((t.op=="+"||t.op=="-"||t.op=="*"||t.op=="/"||t.op==">"||t.op=="<"||t.op==">="||t.op=="<="||t.op=="=="||t.op=="!=")
           && isNumber(t.arg1,a) && isNumber(t.arg2,b)){
            if(t.op=="+"){ v=a+b; folded=true; }
            else if(t.op=="-"){ v=a-b; folded=true; }
            else if(t.op=="*"){ v=a*b; folded=true; }
            else if(t.op=="/" && b!=0){ v=a/b; folded=true; }
            else if(t.op==">"){ v=(a>b)?1:0; folded=true; }
            else if(t.op=="<"){ v=(a<b)?1:0; folded=true; }
            else if(t.op==">="){ v=(a>=b)?1:0; folded=true; }
            else if(t.op=="<="){ v=(a<=b)?1:0; folded=true; }
            else if(t.op=="=="){ v=(a==b)?1:0; folded=true; }
            else if(t.op=="!="){ v=(a!=b)?1:0; folded=true; }
        }
        if(folded){ t.op="="; t.arg1=fmt(v); t.arg2=""; }
        if(!t.result.empty()){
            double rv=0;
            if(t.op=="=" && isNumber(t.arg1,rv)) consts[t.result]=t.arg1;
            else consts.erase(t.result);
        }
        if(t.op=="goto" || t.op=="ifgoto" || t.op=="if_true") consts.clear();
        out.push_back(t);
    }
    return out;
}

std::vector<TacInstr> Optimizer::deadCodeEliminate(const std::vector<TacInstr>& input){
    std::set<int> live;
    std::set<std::string> used;
    bool changed=true;
    while(changed){
        changed=false;
        for(int i=(int)input.size()-1;i>=0;i--){
            const TacInstr& t=input[i];
            bool removable = isPure(t.op) && isTemp(t.result);
            bool keep = live.count(i) || !removable || used.count(t.result);
            if(keep && !live.count(i)){
                live.insert(i); changed=true;
                used.insert(t.arg1); used.insert(t.arg2);
            }
        }
    }
    std::vector<TacInstr> out;
    for(size_t i=0;i<input.size();i++) if(live.count((int)i)) out.push_back(input[i]);
    return out;
}

std::vector<TacInstr> Optimizer::loopInvariantMotion(const std::vector<TacInstr>& input){
    std::vector<TacInstr> code=input;
    for(int iter=0; iter<20; iter++){
        bool moved=false;
        for(size_t gi=0; gi<code.size() && !moved; gi++){
            std::string target;
            if(code[gi].op=="goto") target=code[gi].arg1;
            else if(code[gi].op=="if_true") target=code[gi].arg1;
            else continue;
            int labelIdx=-1;
            for(size_t j=0;j<gi;j++) if(code[j].op=="label" && code[j].result==target){ labelIdx=(int)j; break; }
            if(labelIdx<0) continue;
            std::set<std::string> assigned;
            for(int k=labelIdx+1;k<(int)gi;k++) if(!code[k].result.empty()) assigned.insert(code[k].result);
            std::set<std::string> invariantTemps;
            std::set<int> hoist;
            bool progress=true;
            while(progress){
                progress=false;
                for(int k=labelIdx+1;k<(int)gi;k++){
                    if(hoist.count(k) || !isPure(code[k].op) || code[k].result.empty()) continue;
                    bool a1ok = !assigned.count(code[k].arg1) || invariantTemps.count(code[k].arg1);
                    bool a2ok = !assigned.count(code[k].arg2) || invariantTemps.count(code[k].arg2);
                    if(a1ok && a2ok){ hoist.insert(k); invariantTemps.insert(code[k].result); progress=true; }
                }
            }
            if(hoist.empty()) continue;
            std::vector<TacInstr> hoisted, rest;
            for(size_t k=0;k<code.size();k++){
                if(k==(size_t)labelIdx){ /* inserted below via hoisted-first rebuild */ }
                if(k>=(size_t)labelIdx && k<gi && hoist.count((int)k)) hoisted.push_back(code[k]);
                else rest.push_back(code[k]);
            }
            std::vector<TacInstr> rebuilt;
            for(size_t k=0;k<rest.size();k++){
                if(rest[k].op=="label" && rest[k].result==target){
                    for(size_t h=0;h<hoisted.size();h++) rebuilt.push_back(hoisted[h]);
                }
                rebuilt.push_back(rest[k]);
            }
            code=rebuilt; moved=true;
        }
        if(!moved) break;
    }
    return code;
}

std::vector<TacInstr> Optimizer::optimize(const std::vector<TacInstr>& input){
    std::vector<TacInstr> r=constantFold(input);
    r=deadCodeEliminate(r);
    r=loopInvariantMotion(r);
    r=deadCodeEliminate(r);
    return r;
}
