#include "calc.h"

int main() {
    auto calc = new SetCalculator();
    Set SetA{2,3,4,5,6};
    Set SetB{2,8,5,6};

    calc->AddSet('A', SetA);
    calc->AddSet('B', SetB);
    Set result = calc->Evaluate("A&B"); // 2 5 6
    calc->PrintSet(result);
    return 0;
}
