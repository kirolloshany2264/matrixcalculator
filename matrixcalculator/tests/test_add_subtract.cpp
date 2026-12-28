// test_nover.cpp - written by Nover
// Tests add, subtract, haveSameSize and isSquare with sample input.
#include <iostream>
#include <string>
#include "matrix.h"
using namespace std;

// Prints the expected and actual output, then PASS or FAIL
void check(const string& name, const string& expected, const string& actual)
{
    cout << name << endl;
    cout << "  Expected: " << expected << endl;
    cout << "  Actual:   " << actual << endl;
    cout << "  " << (expected == actual ? "PASS" : "FAIL") << endl;
}

int main()
{
    static matrix A, B, C;

    // Example 1 of the project document
    A.parseMatrix("[1 -2.5 3;4 5.25 6;7 8 9.12]");
    B.parseMatrix("[3 4.2 10.2;12 -1 0;67 2 13]");
    C = A.add(B);
    check("add", "[4 1.7 13.2;16 4.25 6;74 10 22.12]", C.matrixtoString());

    A.parseMatrix("[5+2i 6]");
    B.parseMatrix("[1+i 2]");
    C = A.subtract(B);
    check("subtract complex", "[4+i 4]", C.matrixtoString());

    A.parseMatrix("[1 2 3;4 5 6]");
    B.parseMatrix("[1 2;3 4]");
    check("haveSameSize 2x3 and 2x2", "false", A.haveSameSize(B) ? "true" : "false");
    check("isSquare 2x3", "false", A.isSquare() ? "true" : "false");
    check("isSquare 2x2", "true", B.isSquare() ? "true" : "false");

    return 0;
}
