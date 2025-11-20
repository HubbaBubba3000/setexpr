#include "operations.cpp"
#include <memory>
#include <stdexcept>

//базовый класс узла синтаксического дерева
class INode {
    public:
        virtual ~INode() = default;
        virtual Set evaluate(const SetsMap& sets) const = 0;

};
// узел бинарной операции
class BinOpNode : public INode {
    char Op;
    std::unique_ptr<INode> left;
    std::unique_ptr<INode> right;
    Set evaluate(const SetsMap& sets) const override {
        auto a = left->evaluate(sets);
        auto b = right->evaluate(sets);
        BinaryOperation op = GetOperation(Op);
        return op(a,b);
    };
};
// узел множества
class SetNode : public INode {
    std::string Name;
    Set evaluate(const SetsMap& sets) const override {
        auto it = sets.find(Name);
        if (it == sets.end()) {
            throw std::runtime_error("Unknown set: " + Name);
        }
        return it->second;
    };
};
