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
typedef std::unordered_map<char, Set> SetsMap;
//тип бинарной операции
typedef std::function<Set(Set, Set)> BinaryOperation;
//словарь бинарных операции по знаку
typedef std::unordered_map<char, BinaryOperation> Operations;
