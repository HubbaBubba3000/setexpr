#pragma once

#include <string>
#include <unordered_set>
#include <functional>
#include <unordered_map>

using namespace std;
//тип множества
typedef std::unordered_set<int> Set;
//тип выражения
typedef std::string Expression;
//словарь множеств
typedef std::unordered_map<char,Set> SetsMap;
//тип бинарной операции
typedef std::function<Set(Set,Set)> BinaryOperation;
//словарь бинарных операции по знаку
typedef std::unordered_map<char, BinaryOperation> Operations;

Set Union(Set a, Set b);
Set Intersection(Set a, Set b);
Set Difference(Set a, Set b);
Set SymDifference(Set a, Set b);
Operations InitOperations();
BinaryOperation GetOperation(char c);
