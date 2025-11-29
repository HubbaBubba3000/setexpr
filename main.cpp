#include "calc.h"
#include <exception>
#include <iostream>
#include <set>

int main() {
    SetCalculator calc;
    Set A = {1, 4, 5, 6, 7, 8, 9, 10, 12, 17, 18, 19, 20, 21, 24, 28, 29, 30, 31, 34, 35, 36, 39, 40, 41, 42, 44, 45, 49, 50};
    Set B = {1, 4, 6, 7, 9, 14, 16, 17, 22, 25, 28, 29, 32, 33, 35, 39, 40, 41, 45};
    Set C = {2, 3, 4, 6, 9, 13, 14, 16, 17, 18, 21, 22, 23, 24, 30, 35, 36, 37, 40, 41, 42, 45, 48};
    Set D = {1, 3, 5, 6, 8, 9, 10, 11, 14, 16, 17, 20, 21, 25, 26, 27, 28, 31, 34, 35, 36, 37, 39, 40, 41, 42, 45, 46, 47, 48, 49, 50};

    calc.AddSet('A', A);
    calc.AddSet('B', B);
    calc.AddSet('C', C);
    calc.AddSet('D', D);

    string expr1 = "(((B&D)|C)-((C&A)|(B^D)))^(((A|C)|((B&D)|(A|C)))|((B|C)^C))" ;
    string expr2 ="(((D|C)-((A-B)&(C&B)))-((B|C)^((D-B)|((D^B)^C))))|((B-D)&A)" ;
    string expr3 ="((C|B)-((B^C)-A))^(((B^C)-((B|A)^C))&((B-A)^((A^B)&(C|A))))";

    try {
        Set result = calc.Evaluate(expr3);
        std::set<int> sortedresult(result.begin(), result.end()) ;
        // calc.PrintSet(result);
        cout << "answer : {";
        for (auto iter = sortedresult.begin(); iter != sortedresult.end(); ++iter) {
            cout << *iter << " ";
        }
        cout << "}\n";
    } catch (exception e) {
        cout << e.what() << endl;
    }
    return 0;
}
