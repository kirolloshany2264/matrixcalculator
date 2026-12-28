#include <iostream>
#include <string>
#include <cmath>
#include "matrix.h"
using namespace std;

int main()
{
    static matrix A, B, C;
    string line, op;

    getline(cin, line);
    if (!A.parseMatrix(line))
    {
        cout << "ERROR";
        return 0;
    }

    getline(cin, op);

    if (op == "+" || op == "-" || op == "*" || op == "/")
    {
        getline(cin, line);
        if (!B.parseMatrix(line))
        {
            cout << "ERROR";
            return 0;
        }

        if (op == "+")
            C = A.add(B);
        else if (op == "-")
            C = A.subtract(B);
        else if (op == "*")
            C = A.multiply(B);
        else
            C = A.divide(B);
    }
    else if (op == "T")
    {
        C = A.transpose();
    }
    else if (op == "D")
    {
        float re, im;
        A.determinant(re, im);

        // round to 4 decimal places
        re = floor(re * 10000 + 0.5f) / 10000;
        im = floor(im * 10000 + 0.5f) / 10000;

        if (im == 0)
            cout << re;
        else
        {
            if (re != 0)
            {
                cout << re;
                if (im > 0) cout << '+';
            }
            if (im == -1) cout << '-';
            else if (im != 1) cout << im;
            cout << 'i';
        }
        return 0;
    }
    else if (op == "I")
    {
        C = A.inverse();
    }
    else if (op == "^")
    {
        getline(cin, line);

        istringstream ss(line);
        int exponent;
        string extra;

        // must be one integer and nothing after it
        if (!(ss >> exponent) || (ss >> extra))
        {
            cout << "ERROR";
            return 0;
        }

        C = A.power(exponent);
    }
    else
    {
        cout << "ERROR";
        return 0;
    }

    cout << C.matrixtoString();
    return 0;
}
