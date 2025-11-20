#include <string>
#include <unordered_set>
#include <functional>
#include <unordered_map>


class Set : public  std::unordered_set<int> {
    std::string Name;

};
typedef std::string Expression;
typedef std::unordered_map<std::string,Set> SetsMap;

typedef std::function<Set(Set,Set)> BinaryOperation;
typedef std::unordered_map<char, BinaryOperation> Operations;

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
        if(b.find(it) != b.end()) {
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
    for (auto it : a) {
        if(b.find(it) == b.end()) {
            c.insert(it);
        }
    }
    return c;
}

Operations m_oper;

Operations InitOperations() {
    m_oper['|'] = Union;
    m_oper['&'] = Intersection;
    m_oper['-'] = Difference;
    m_oper['^'] = SymDifference;

    return m_oper;
}

BinaryOperation GetOperation(char c) {
    return m_oper[c];
}
