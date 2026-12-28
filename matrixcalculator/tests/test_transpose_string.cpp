// test_abanoub.cpp - written by Abanoub
// Tests transpose and matrixtoString with sample input.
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

    // Example 3 of the project document
    A.parseMatrix("[1 -2.5;4 5.2]");
    C = A.transpose();
    check("transpose", "[1 4;-2.5 5.2]", C.matrixtoString());

    A.parseMatrix("[1 2 3;4 5 6]");
    C = A.transpose();
    check("transpose 2x3", "[1 4;2 5;3 6]", C.matrixtoString());

    A.parseMatrix("[3+4i -i 0 2i]");
    check("matrixtoString complex", "[3+4i -i 0 2i]", A.matrixtoString());

    return 0;
}
