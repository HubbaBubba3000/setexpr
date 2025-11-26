#include "ast.h"
#include "operations.h"
#include <memory>
Set BinOpNode::evaluate(const SetsMap& sets) const {
    auto a = left->evaluate(sets);
    auto b = right->evaluate(sets);
    BinaryOperation op = m_operm->GetOperation(Op);
    if (op) {
        Set res = op(a,b);
        cout << "make oper :" << Op;
        for (int r : res) {
            cout << r << " ";
        }
        cout << endl;
        return res;
    }
    return {-1};
};
void BinOpNode::SetOperator(const char op) {
    Op = op;
}
Set SetNode::evaluate(const SetsMap& sets) const {
    auto it = sets.find(Name);
    if (it == sets.end()) {
        throw std::runtime_error(&"Unknown set: " [Name] );
    }
    return it->second;
};
