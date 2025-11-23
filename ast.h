#pragma once
#include <iostream>
#include "operations.h"
#include <memory>
#include <stdexcept>

class SetCalculator {
    SetCalculator();
    void AddSet(char Name, Set& set);
};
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
    std::unique_ptr<INode> left;
    std::unique_ptr<INode> right;
    BinOpNode(const char op) : Op(op) {}
    BinOpNode(std::unique_ptr<INode> l,std::unique_ptr<INode> r)
        : left(std::move(l)), right(std::move(r)) {}

    Set evaluate(const SetsMap& sets) const;
};

// узел множества
class SetNode : public INode {
public:
    char Name;
    SetNode(const char n) {Name = n;}
    Set evaluate(const SetsMap& sets) const;
};
