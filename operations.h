#pragma once

#include "types.h"

class OperManager {
private:
    Operations m_oper;

    void InitOperations();

public:
    OperManager();

    BinaryOperation GetOperation(char c) const;
};

Set Union(Set a, Set b);
Set Intersection(Set a, Set b);
Set Difference(Set a, Set b);
Set SymDifference(Set a, Set b);
