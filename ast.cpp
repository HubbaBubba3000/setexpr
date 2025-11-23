#include "ast.h"
Set BinOpNode::evaluate(const SetsMap& sets) const override {
    auto a = left->evaluate(sets);
    auto b = right->evaluate(sets);
    BinaryOperation op = GetOperation(Op);
    return op(a,b);
};
Set SetNode::evaluate(const SetsMap& sets) const override {
    auto it = sets.find(Name);
    if (it == sets.end()) {
        throw std::runtime_error(&"Unknown set: " [Name] );
    }
    return it->second;
};
