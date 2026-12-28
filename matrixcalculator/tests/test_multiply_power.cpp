// test_demiana.cpp - written by Demiana
// Tests the class, multiply and power with sample input.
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

    check("empty matrix rows", "0", to_string(A.getRows()));
    check("empty matrix columns", "0", to_string(A.getColumns()));

    A.parseMatrix("[1 2 3;4 5 6]");
    B.parseMatrix("[1;1;1]");
    C = A.multiply(B);
    check("multiply", "[6;15]", C.matrixtoString());

    A.parseMatrix("[i]");
    C = A.multiply(A);
    check("multiply complex", "[-1]", C.matrixtoString());

    // Example 2 of the project document
    A.parseMatrix("[1 -2.5;4 5.2]");
    C = A.power(2);
    check("power", "[-9 -15.5;24.8 17.04]", C.matrixtoString());

    return 0;
}
