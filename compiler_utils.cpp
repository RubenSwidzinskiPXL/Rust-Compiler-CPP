#include <string>
#include <map>
#include "optimizer.h"
#include "type_checker.h"
#include "ast.h"
#include <iostream>

using namespace std;

struct Table
{
    // Dit is veel minder ingewikkeld dan een eigen linked list implementeren
    std::multimap<std::string, int> symbolTable;
    Table() {}
    Table(std::multimap<std::string, int> st) : symbolTable(st) {}
    void update(std::string key, int value)
    {
        symbolTable.insert({key, value});
    }
};

struct IntAndTable
{
    int value;
    Table *t;
};

struct Stm_
{
    virtual int maxargs() = 0;
    virtual Table *interp(Table *t) = 0;
};

struct Exp_
{
    virtual int maxargs() = 0;
    virtual IntAndTable interp(Table *t) = 0;
};

struct ExpList_
{
    virtual int maxargs() = 0;
    virtual void interp(Table *t) = 0;
};

typedef Stm_ *Stm;
typedef Exp_ *Exp;
typedef ExpList_ *ExpList;

struct AssignStm : public Stm_
{
    string id;
    Exp exp;
    int maxargs() override { return exp->maxargs(); }
    AssignStm(string i, Exp e);
    Table *interp(Table *t) override
    {
        IntAndTable iat = exp->interp(t);
        iat.t->update(id, iat.value);
        return iat.t;
    }
};

struct PrintStm : public Stm_
{
    ExpList exps;
    int maxargs() override { return exps->maxargs(); }
    PrintStm(ExpList es);
    Table *interp(Table *t) override
    {
        exps->interp(t);
        return t;
    }
};

struct CompoundStm : public Stm_
{
    Stm stm1, stm2;
    int maxargs() override { return std::max(stm1->maxargs(), stm2->maxargs()); }
    CompoundStm(Stm s1, Stm s2);
    Table *interp(Table *t) override
    {
        t = stm1->interp(t);
        return stm2->interp(t);
    }
};

struct IdExp : public Exp_
{
    string id;
    int maxargs() override { return 0; }
    IdExp(string i);
    IntAndTable interp(Table *t) override
    {
        return {t->symbolTable.find(id)->second, t};
    }
};

struct NumExp : public Exp_
{
    int num;
    int maxargs() override { return 0; }
    NumExp(int n);
    IntAndTable interp(Table *t) override
    {
        return {num, t};
    }
};

typedef enum
{
    Plus,
    Minus,
    Times,
    Div
} Binop;

struct OpExp : public Exp_
{
    Binop oper;
    Exp left;
    Exp right;
    
    int maxargs() override { return std::max(left->maxargs(), right->maxargs()); }
    OpExp(Exp l, Binop op, Exp r);
    IntAndTable interp(Table *t) override
    {
        IntAndTable l = left->interp(t);
        IntAndTable r = right->interp(l.t);
        int result;
        switch (oper)
        {
        case Plus:
            result = l.value + r.value;
            break;
        case Minus:
            result = l.value - r.value;
            break;
        case Times:
            result = l.value * r.value;
            break;
        case Div:
            result = l.value / r.value;
            break;
        }
        return {result, r.t};
    }
};

struct EseqExp : public Exp_
{
    Stm stm;
    Exp exp;
    int maxargs() override { return std::max(stm->maxargs(), exp->maxargs()); }
    EseqExp(Stm s, Exp e);
    IntAndTable interp(Table *t) override
    {
        t = stm->interp(t);
        return exp->interp(t);
    }
};

struct PairExpList : public ExpList_
{
    Exp head;
    ExpList tail;
    int maxargs() override { return std::max(head->maxargs(), 1 + tail->maxargs()); }
    PairExpList(Exp h, ExpList t);
    void interp(Table *t) override
    {
        IntAndTable iat = head->interp(t);
        cout << iat.value << " ";
        tail->interp(iat.t);
    }
};

struct LastExpList : public ExpList_
{
    Exp last;
    int maxargs() override { return 1; };
    LastExpList(Exp l);
    void interp(Table *t) override
    {
        IntAndTable iat = last->interp(t);
        cout << iat.value << endl;
    }
};

// Implementeer alle constructors.
AssignStm::AssignStm(string i, Exp e) : id(i), exp(e) {}
PrintStm::PrintStm(ExpList es) : exps(es) {}
CompoundStm::CompoundStm(Stm s1, Stm s2) : stm1(s1), stm2(s2) {}
IdExp::IdExp(string i) : id(i) {}
NumExp::NumExp(int n) : num(n) {}
OpExp::OpExp(Exp l, Binop op, Exp r) : oper(op), left(l), right(r) {}
EseqExp::EseqExp(Stm s, Exp e) : stm(s), exp(e) {}
PairExpList::PairExpList(Exp h, ExpList t) : head(h), tail(t) {}
LastExpList::LastExpList(Exp l) : last(l) {}

void compile(const Statement* stmt) {
    // Eerst type checking
    TypeChecker checker;
    try {
        checker.check(stmt);
    } catch (const std::runtime_error& e) {
        std::cerr << "Type error: " << e.what() << std::endl;
        return;
    }
    
    // Dan optimalisatie
    Optimizer optimizer;
    if (auto let = dynamic_cast<const LetStatement*>(stmt)) {
        ExprPtr optimized = optimizer.optimizeExpression(let->getInitializer());
        // Gebruik de geoptimaliseerde expressie voor code generatie
    }
    
    // Code generatie zou hier komen
}


// Perhaps this is ever needed again for testing
// int main()
// { // a:=5+3; b:=(print(a, a-1), 10*a); print(b)
//     Stm prog =
//         new CompoundStm(
//             new AssignStm(
//                 "a",
//                 new OpExp(new NumExp(5), Plus, new NumExp(3))),
//             new CompoundStm(
//                 new AssignStm(
//                     "b",
//                     new EseqExp(
//                         new PrintStm(
//                             new PairExpList(
//                                 new IdExp("a"),
//                                 new LastExpList(
//                                     new OpExp(new IdExp("a"), Minus, new NumExp(1))))),
//                         new OpExp(new NumExp(10), Times, new IdExp("a")))),
//                 new PrintStm(new LastExpList(new IdExp("b")))));
//     std::cout << "MaxArgs: " << (prog->maxargs()) << "\n";
//     prog->interp(new Table());
    
//     return 0;
// }
