#pragma once
#include "types.h"
#include <iostream>
#include "parser.h"

//класс калькулятора множеств
class SetCalculator {
    // словарь множеств для выражения. индексируется по имени множества (A-Z)
    SetsMap* m_sets;
    Parser* parser;
    //корневой узел
    BinOpNode* root;
public:
    SetCalculator();
    ~SetCalculator();
    //добавляет множество в словарь
    void AddSet(char Name, Set& set);
    //поочередно вычисляет выражение с использованием множеств добавленных в словаре
    Set Evaluate(const std::string& expression);
    // выводит множество на экран
    void PrintSet(const Set& set);
};
