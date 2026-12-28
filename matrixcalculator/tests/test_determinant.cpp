// test_determinant.cpp - written by Yousab
// Tests determinant with sample input.
// main() is tested by running the full program.
#include <iostream>
#include <cmath>
#include "matrix.h"
using namespace std;

// Compares with a small tolerance because float is not exact
void check(const char* name, const char* text, float expectedReal, float expectedImg)
{
    static matrix A;
    float re, im;
    A.parseMatrix(text);
    A.determinant(re, im);

    cout << name << " " << text << endl;
    cout << "  Expected: real = " << expectedReal << ", img = " << expectedImg << endl;
    cout << "  Actual:   real = " << re << ", img = " << im << endl;

    bool ok = fabs(re - expectedReal) < 0.001 && fabs(im - expectedImg) < 0.001;
    cout << "  " << (ok ? "PASS" : "FAIL") << endl;
}

int main()
{
    // Example 4 of the project document
    check("determinant 2x2", "[1 -2.5;4 5.2]", 15.2f, 0);
    check("determinant 3x3", "[10 2.13 3;-5 0 4;16.5 1 8]", 170.78f, 0);
    check("determinant complex", "[1+i 2;0 1-i]", 2, 0);
    check("singular", "[1 2;2 4]", 0, 0);
    return 0;
}
