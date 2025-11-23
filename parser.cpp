#include "parser.h"

    Parser::Parser(SetsMap& sets) { SetSets(sets); }

    void Parser::SetSets(SetsMap& sets) { m_sets = &sets; }
    void Parser::AddSet(char name, Set& set) { m_sets->insert({name, set}); }

    // проверяет является ли символ оператором
    bool Parser::isOperator(const char token) {
        return token == '|' || token == '&' || token == '-' || token == '^';
    }

    bool Parser::isSetName(const char token) {
            if (token == ' ') return false;
            return std::isalpha(token) && !isOperator(token);
        }
    // разделаяет выражение на токены
    std::vector<char> Parser::tokenize(const std::string& expression) {
            std::vector<char> tokens;
            char* current;

            for (size_t i = 0; i < expression.length(); ++i) {
                char c = expression[i];

                if (std::isspace(c)) {
                    if (current) {
                        tokens.push_back(*current);
                    }
                    continue;
                }

                if (isOperator(c) || c == '(' || c == ')') {
                    if ( std::string(1, c).empty()) {
                        tokens.push_back(*current);
                        continue;
                    }
                    tokens.push_back(c);
                }
                else if (std::isalnum(c) || c == '_') {
                    current += c;
                }
                else {
                    throw std::runtime_error("Invalid character: " + std::string(1, c));
                }
            }

            if (!current) {
                tokens.push_back(*current);
            }

            return tokens;
        }

    std::unique_ptr<INode> Parser::Parse(std::string expr) {

        std::vector<char> tokens = tokenize(expr);
                std::vector<char> output;
                std::stack<char> operators;

                // Приоритеты операторов
                std::unordered_map<std::string, int> precedence{
                    {"|", 1}, {"^", 1}, {"-", 2}, {"&", 3}
                };

                // Алгоритм сортировочной станции
                for (const char& token : tokens) {
                    if (isSetName(token)) {
                        output.push_back(token);
                    }
                    else if (token == '(') {
                        operators.push(token);
                    }
                    else if (token == ')') {
                        while (!operators.empty() && operators.top() != '(') {
                            output.push_back(operators.top());
                            operators.pop();
                        }
                        if (operators.empty()) {
                            throw std::runtime_error("Mismatched parentheses");
                        }
                        operators.pop(); // удаляем "("
                    }
                    else if (isOperator(token)) {
                        while (!operators.empty() &&
                               operators.top() != '(' &&
                               precedence[&operators.top()] >= precedence[&token]) {
                            output.push_back(operators.top());
                            operators.pop();
                        }
                        operators.push(token);
                    }
                }

                // Выталкиваем оставшиеся операторы
                while (!operators.empty()) {
                    if (operators.top() == '(') {
                        throw std::runtime_error("Mismatched parentheses");
                    }
                    output.push_back(operators.top());
                    operators.pop();
                }

                // Строим AST из обратной польской записи
                return buildAST(output);
    }
        std::unique_ptr<INode> Parser::buildAST(const std::vector<char> rpn) {
           std::stack<std::unique_ptr<INode>> stack;

           for (const char& token : rpn) {
               if (isSetName(token)) {
                   stack.push(std::make_unique<SetNode>(token));
               }
               else if (isOperator(token)) {
                   if (stack.size() < 2) {
                       throw std::runtime_error(&"Not enough operands for operator: " [ token]);
                   }

                   auto right = std::move(stack.top()); stack.pop();
                   auto left = std::move(stack.top()); stack.pop();

                   std::unique_ptr<INode> node;

                   if (precedence[token]) {
                       node = std::make_unique<BinOpNode>(std::move(left), std::move(right));
                   }
                   // if (token == "|") {
                   //     node = std::make_unique<UnionNode>(std::move(left), std::move(right));
                   // }

                   stack.push(std::move(node));
               }
           }

           if (stack.size() != 1) {
               throw std::runtime_error("Invalid expression");
           }

           return std::move(stack.top());
       }
