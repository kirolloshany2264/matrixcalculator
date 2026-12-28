#pragma once
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

class matrix
{
private:

    int rows;
    int columns;

    float real[100][100];
    float img[100][100];


public:

    matrix()
    {
        rows = 0;
        columns = 0;

        for (int i = 0; i < 100; i++)
        {
            for (int j = 0; j < 100; j++)
            {
                real[i][j] = 0;
                img[i][j] = 0;
            }
        }
    }


    bool parseMatrix(const string& input);

    string matrixtoString() const;

    int getRows() const
    {
        return rows;
    }

    int getColumns() const
    {
        return columns;
    }


    matrix add(const matrix& other) const;

    matrix subtract(const matrix& other) const;

    matrix multiply(const matrix& other) const;

    matrix power(int exponent) const;

    matrix transpose() const;

    void determinant(float& realResult, float& imgResult) const;

    matrix inverse() const;

    matrix divide(const matrix& other) const;

    bool isSquare() const;

    bool haveSameSize(const matrix& other) const;

};
