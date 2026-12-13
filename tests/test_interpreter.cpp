#include "../include/interpreter.h"
#include <iostream>
#include <cassert>
#include <sstream>
static std::string joined(const std::vector<std::string>& v){
    std::ostringstream o;
    for(size_t i=0;i<v.size();i++){ if(i) o<<"\n"; o<<v[i]; }
    return o.str();
}
static std::string runSrc(const std::string& src, Interpreter& interp){
    auto ast=parseSource(src);
    return joined(interp.run(ast));
}
int main(){
    Interpreter interp;
    // Arithmetic, loop and print
    assert(runSrc("Integer s = 0; for (Integer i = 0; i < 5; i = i + 1) { s = s + i * 10; } print(s);", interp)=="100");
    assert(interp.errors().empty());
    // Recursion + function return
    assert(runSrc("function fact(Integer n) -> Integer { if (n <= 1) { return 1; } return n * fact(n - 1); } print(fact(5));", interp)=="120");
    // Student-style program: function grade + class object + void method
    {
        std::string out=runSrc(
            "class Student { String name; Integer marks; method show() { print(\"student record\"); } }"
            "function grade(Integer avg) -> String { if (avg >= 50) { return \"Pass\"; } else { return \"Fail\"; } }"
            "Integer total = 0; for (Integer i = 0; i < 5; i = i + 1) { total = total + i * 10; }"
            "Integer avg = total / 5; Student s = new Student();"
            "print(avg); print(grade(avg)); print(s.show());", interp);
        assert(out=="20\nFail\nstudent record");
    }
    // Inheritance: inherited field and overridden method dispatch
    {
        std::string out=runSrc(
            "class Animal { String species; method speak() { print(\"...\"); } }"
            "class Dog inherits Animal { String breed; method speak() { print(\"woof\"); } }"
            "Dog d = new Dog(); d = new Dog(); print(d.species); print(d.speak());", interp);
        // species is default empty string; speak overridden in Dog
        assert(out=="\nwoof");
    }
    // Float arithmetic with promotion
    assert(runSrc("Float y = 1.5 + 2.25; print(y);", interp)=="3.75");
    // Regression: unbounded recursion is a collected error, not a crash
    runSrc("function loop() -> Integer { return loop(); } print(loop());", interp);
    assert(!interp.errors().empty());
    assert(interp.errors()[0].find("call depth")!=std::string::npos);
    assert(runSrc("print(1);", interp)=="1");
    // Regression: callee must not see caller's locals (no dynamic scoping)
    assert(runSrc("Integer x = 1; function getx() -> Integer { return x; } function caller() -> Integer { Integer x = 5; return getx(); } print(caller());", interp)=="1");
    assert(interp.errors().empty());
    // Regression: class field shadows same-named global inside methods
    {
        std::string out=runSrc(
            "class C { Integer v; method bump() { v = 7; } method show() { print(v); } }"
            "Integer v = 99; C c = new C(); print(c.bump()); print(v); print(c.show());", interp);
        assert(out=="99\n7");
        assert(interp.errors().empty());
    }
    // Regression: nested class-typed field is fully initialized
    {
        std::string out=runSrc(
            "class Inner { Integer x; } class Outer { Inner inner; }"
            "Outer o = new Outer(); print(o.inner.x);", interp);
        assert(out=="0");
        assert(interp.errors().empty());
    }
    // Regression: self-referential class construction terminates (depth-guarded)
    assert(runSrc("class Node { Node next; Integer val; } Node n = new Node(); print(n.val);", interp)=="0");
    assert(interp.errors().empty());
    // Regression: overloaded methods dispatch by arity
    {
        std::string out=runSrc(
            "class C { method show() { print(\"none\"); } method show(Integer n) { print(\"one\"); } }"
            "C c = new C(); print(c.show()); print(c.show(5));", interp);
        assert(out=="none\none");
        assert(interp.errors().empty());
    }
    // Regression: bare sibling-method call resolves via this
    {
        std::string out=runSrc(
            "class C { method helper() { print(\"help\"); } method main2() { print(helper()); } }"
            "C c = new C(); print(c.main2());", interp);
        assert(out=="help");
        assert(interp.errors().empty());
    }
    // Regression: equality is type-aware (identity for objects)
    {
        std::string out=runSrc(
            "class A { } A a = new A(); A b = new A();"
            "print(a == b); print(a == a); print(\"x\" == 0); print(\"s\" == \"s\");", interp);
        assert(out=="0\n1\n0\n1");
        assert(interp.errors().empty());
    }
    // Runtime failure is reported, not a crash
    runSrc("Integer x = 10; Integer z = 0; print(x / z);", interp);
    assert(!interp.errors().empty());
    std::cout<<"test_interpreter: PASS\n";
    return 0;
}
