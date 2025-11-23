#include "calc.h"

SetCalculator::SetCalculator() {
    parser = new Parser(*m_sets);
}
void SetCalculator::AddSet(char Name, Set& set) {
    (*m_sets)[Name] = set;
}

Set SetCalculator::Evaluate(const std::string& expression) {
    try {
        auto ast = parser->Parse(expression);
        return ast->evaluate(*m_sets);
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return {};
    }
}

void SetCalculator::PrintSet(const Set& set) {
    std::cout << "{ ";
    for (const auto& item : set) {
        std::cout << item << " ";
    }
    std::cout << "}" << std::endl;
}
