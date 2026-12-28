// test_kero.cpp - written by Kero
// Tests parseMatrix with sample input.
#include <iostream>
#include <string>
#include "matrix.h"
#include "matrix.cpp"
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

    check("valid matrix", "true", A.parseMatrix("[10 2.13 3;-5 0 4;16.5 1 8]") ? "true" : "false");
    check("values", "[10 2.13 3;-5 0 4;16.5 1 8]", A.matrixtoString());
    check("complex values", "true", A.parseMatrix("[3+4i -2i]") ? "true" : "false");

    // Example 6 of the project document
    check("different columns", "false", A.parseMatrix("[1 -2.5 10;4 5.2]") ? "true" : "false");
    check("missing bracket", "false", A.parseMatrix("[1 2") ? "true" : "false");
    check("letter", "false", A.parseMatrix("[1 a]") ? "true" : "false");

    return 0;
}
