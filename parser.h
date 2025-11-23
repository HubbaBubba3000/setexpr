#pragma once

#include "ast.h"
#include "types.h"
#include <memory>
#include <stack>
#include <stdexcept>
#include <string>
// парсер синтаксического дерева
// алгоритм сортировочной станции
class Parser {
    // приоритеты для операции
    std::unordered_map<char, int> precedence{
        {'|', 1},
        {'^', 1},
        {'-', 2},
        {'&', 3}
    };

    std::stack<char> operators;
    std::string out;
    SetsMap* m_sets;

public:
    //конструктор парсера
    Parser(SetsMap& sets);
    //добавляет множество в словать
    void AddSet(char name, Set& set);
    // парсит выражение алгоритмом сортировочной станции
    std::unique_ptr<INode> Parse(std::string expr);
private:
    //инициализация словаря
    void SetSets(SetsMap& sets);
    // проверяет является ли символ оператором
    bool isOperator(const char token);
    //проверяет является ли символ множеством
    bool isSetName(const char token);
    // разделаяет выражение на токены
    std::vector<char> tokenize(const std::string& expression);
    //строит синтаксическое дерево для токенизированного выражения
    std::unique_ptr<INode> buildAST(const std::vector<char> rpn);
};
