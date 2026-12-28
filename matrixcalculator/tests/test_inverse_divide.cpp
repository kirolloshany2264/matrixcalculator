// test_mina.cpp - written by Mina
// Tests inverse and divide with sample input.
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

    // Example 5 of the project document
    A.parseMatrix("[1 -2.5;4 5.2]");
    C = A.inverse();
    check("inverse", "[0.3421 0.1645;-0.2632 0.0658]", C.matrixtoString());

    A.parseMatrix("[5 6;7 8]");
    B.parseMatrix("[1 2;3 4]");
    C = A.divide(B);
    check("divide", "[-1 2;-2 3]", C.matrixtoString());

    A.parseMatrix("[1]");
    B.parseMatrix("[i]");
    C = A.divide(B);
    check("divide complex", "[-i]", C.matrixtoString());

    return 0;
}
