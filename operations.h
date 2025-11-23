#pragma once

#include "types.h"

Set Union(Set a, Set b);
Set Intersection(Set a, Set b);
Set Difference(Set a, Set b);
Set SymDifference(Set a, Set b);
Operations InitOperations();
BinaryOperation GetOperation(char c);
