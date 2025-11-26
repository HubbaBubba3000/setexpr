#pragma once
#include <iostream>
#include "operations.h"
#include "types.h"
#include <memory>
#include <stdexcept>
//базовый класс узла синтаксического дерева
class INode {
public:
  virtual ~INode() = default;
  virtual Set evaluate(const SetsMap &sets) const = 0;
};
// узел бинарной операции
class BinOpNode : public INode {
public:
    char Op;
    OperManager* m_operm;
    std::unique_ptr<INode> left;
    std::unique_ptr<INode> right;
    BinOpNode(std::unique_ptr<INode> l,std::unique_ptr<INode> r)
        : left(std::move(l)), right(std::move(r)) {
            m_operm = new OperManager();
        }

    void SetOperator(const char op);
    Set evaluate(const SetsMap &sets) const override;
};

// узел множества
class SetNode : public INode {
public:
    char Name;
    SetNode(const char n) {Name = n;}
    Set evaluate(const SetsMap& sets) const override;

};
