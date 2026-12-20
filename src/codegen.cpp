#include "codegen.h"
#include <cstdlib>

const char* MachineCodeGenerator::regs_[] = {"rax","rbx","rcx","rdx","rsi","rdi","r8","r9"};

bool MachineCodeGenerator::isNumber(const std::string& s){
    if(s.empty()) return false;
    char* end=NULL;
    std::strtod(s.c_str(), &end);
    return end && *end=='\0';
}

void MachineCodeGenerator::emit(const std::string& line){ code_.push_back(line); }

std::string MachineCodeGenerator::operand(const std::string& nameOrImm){
    if(nameOrImm.empty()) return "0";
    if(isNumber(nameOrImm)) return nameOrImm;
    return dest(nameOrImm);
}

std::string MachineCodeGenerator::dest(const std::string& name){
    std::map<std::string,std::string>::iterator it=regOf_.find(name);
    if(it!=regOf_.end()) return it->second;
    if(nextReg_<8){ regOf_[name]=regs_[nextReg_++]; return regOf_[name]; }
    std::map<std::string,int>::iterator sit=slotOf_.find(name);
    if(sit==slotOf_.end()){ sit=slotOf_.insert(std::make_pair(name, 8*(++nextSlot_))).first; }
    return "[rbp-"+std::to_string(sit->second)+"]";
}

void MachineCodeGenerator::binary(const TacInstr& t){
    std::string d=dest(t.result);
    std::string a=operand(t.arg1);
    std::string b=operand(t.arg2);
    if(t.op=="+"){ emit("mov "+d+", "+a); emit("add "+d+", "+b); }
    else if(t.op=="-"){ emit("mov "+d+", "+a); emit("sub "+d+", "+b); }
    else if(t.op=="*"){ emit("mov "+d+", "+a); emit("imul "+d+", "+b); }
    else if(t.op=="/"){
        emit("mov rax, "+a);
        emit("cqo");
        emit("idiv "+b);
        if(d!="rax") emit("mov "+d+", rax");
    }
}

void MachineCodeGenerator::compare(const TacInstr& t){
    std::string d=dest(t.result);
    std::string a=operand(t.arg1);
    std::string b=operand(t.arg2);
    std::string cc = t.op==">"? "setg" : t.op=="<" ? "setl" : t.op==">=" ? "setge" : t.op=="<=" ? "setle" : t.op=="==" ? "sete" : "setne";
    std::string lt="Lcmp"+std::to_string(++labelCounter_);
    emit("mov r10, 0");
    emit("cmp "+a+", "+b);
    emit(std::string(cc=="setg"?"jg":cc=="setl"?"jl":cc=="setge"?"jge":cc=="setle"?"jle":cc=="sete"?"je":"jne")+" "+lt);
    emit("mov r10, 1");
    emit(lt+":");
    if(d!="r10") emit("mov "+d+", r10");
}

std::vector<std::string> MachineCodeGenerator::generate(const std::vector<TacInstr>& tac){
    code_.clear(); regOf_.clear(); slotOf_.clear(); nextReg_=0; nextSlot_=0; labelCounter_=0;
    emit("; Zara machine code (x86-64, Intel syntax)");
    emit(".text");
    emit(".globl _start");
    emit("_start:");
    emit("push rbp");
    emit("mov rbp, rsp");
    for(size_t i=0;i<tac.size();i++){
        const TacInstr& t=tac[i];
        if(t.op=="label"){ emit(t.result+":"); }
        else if(t.op=="class"){ emit("; class "+t.arg1); }
        else if(t.op=="="){
            std::string d=dest(t.result);
            std::string s=operand(t.arg1);
            if(!d.empty() && d[0]=='[' && !s.empty() && s[0]=='['){ emit("mov rax, "+s); emit("mov "+d+", rax"); }
            else emit("mov "+d+", "+s);
        }
        else if(t.op=="+"||t.op=="-"||t.op=="*"||t.op=="/"){ binary(t); }
        else if(t.op==">"||t.op=="<"||t.op==">="||t.op=="<="||t.op=="=="||t.op=="!="){ compare(t); }
        else if(t.op=="goto"){ emit("jmp "+t.arg1); }
        else if(t.op=="ifgoto"){ emit("cmp "+operand(t.arg1)+", 0"); emit("je "+t.arg2); }
        else if(t.op=="if_true"){ emit("cmp "+operand(t.arg1)+", 0"); emit("jne "+t.arg1); }
        else if(t.op=="print"){
            if(!t.arg1.empty() && (t.arg1[0]=='"' || t.arg1[0]=='\'')){ emit("mov rdi, 0   ; string literal "+t.arg1+" (relocated by linker)"); }
            else emit("mov rdi, "+operand(t.arg1));
            emit("call print_int");
        }
        else if(t.op=="ret"){
            if(!t.arg1.empty()) emit("mov rax, "+operand(t.arg1));
            emit("ret");
        }
        else if(t.op=="call"){
            // TAC stores the comma-joined argument places in arg2.
            std::vector<std::string> params;
            std::string cur;
            for(size_t k=0;k<=t.arg2.size();k++){
                if(k==t.arg2.size()||t.arg2[k]==','){
                    if(!cur.empty()){ size_t b=cur.find_first_not_of(" "); size_t e=cur.find_last_not_of(" "); params.push_back(cur.substr(b, e-b+1)); cur.clear(); }
                } else cur+=t.arg2[k];
            }
            const char* argRegs[]={"rdi","rsi","rdx","rcx","r8","r9"};
            for(size_t k=0;k<params.size() && k<6;k++) emit(std::string("mov ")+argRegs[k]+", "+operand(params[k]));
            emit("call "+t.arg1);
            if(!t.result.empty()) emit("mov "+dest(t.result)+", rax");
        }
        else if(t.op=="new"){ emit("; new "+t.arg1+" (vtable = "+t.arg1+"_vtable)"); emit("mov rdi, "+t.arg1+"_size   ; sizeof("+t.arg1+") from Week 9 OOP layout"); emit("call new_object"); if(!t.result.empty()) emit("mov "+dest(t.result)+", rax"); }
        else if(t.op=="index"){ emit("; index: "+t.toString()); emit("mov "+dest(t.result)+", "+operand(t.arg1)); }
        else if(t.op=="member"){ emit("; member access: "+t.toString()); emit("mov "+dest(t.result)+", "+operand(t.arg1)); }
        else { emit("; "+t.toString()); }
    }
    emit("mov rax, 60");
    emit("xor rdi, rdi");
    emit("syscall");
    return code_;
}
