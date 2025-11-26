#include "operations.h"
#include "types.h"
#include <stdexcept>
//обьеднинение
Set Union(Set a, Set b) {
    //множество с содержит все элементы а
    Set c = a;
    // если во множестве b есть элементы не находящиеся в a то добавляем их в с
    for (auto it : b) {
        if(a.find(it) == a.end()) {
            c.insert(it);
        }
    }
    return c;
}
//пересечение
Set Intersection(Set a, Set b) {
    Set c;
    // если во множестве a есть элементы находящиеся в b то добавляем их в с
    for (auto it : a) {
        if(b.find(it) != b.end()) {
            c.insert(it);
        }
    }
    // если во множестве b есть элементы находящиеся в a то добавляем их в с
    for (auto it : b) {
        if(a.find(it) != a.end()) {
            c.insert(it);
        }
    }
    return c;
}
//вычитание
Set Difference(Set a, Set b) {
    Set c;
    //выбираем элементы a которые не содержатся в b
    for (auto it : a) {
        if(b.find(it) == b.end()) {
            c.insert(it);
        }
    }
    return c;
}
//симметричное вычитание
Set SymDifference(Set a, Set b) {
    Set c;
    // если во множестве a есть элементы не находящиеся в b то добавляем их в с
    for (auto it : a) {
        if(b.find(it) == b.end()) {
            c.insert(it);
        }
    }
    // если во множестве b есть элементы не находящиеся в a то добавляем их в с
    for (auto it : b) {
        if(a.find(it) == a.end()) {
            c.insert(it);
        }
    }
    return c;
}

void OperManager::InitOperations() {
    m_oper['|'] = Union;         // ∪ -> |
    m_oper['&'] = Intersection;  // ∩ -> &
    m_oper['-'] = Difference;    // \ -> -
    m_oper['^'] = SymDifference; // ∆ -> ^
}

OperManager::OperManager() {
    InitOperations();
}

BinaryOperation OperManager::GetOperation(char c) const {
    auto it = m_oper.find(c);
    if (it == m_oper.end()) {
        throw std::invalid_argument("Unknown operation: ''" + std::string(1, c) + "''");
    }
    return it->second;
}
