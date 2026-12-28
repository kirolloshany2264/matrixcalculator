#include "matrix.h"
#include <cstdlib>
#include <sstream>
#include <cmath>

using namespace std;


// Parse a single real or complex number
static bool parseElement(const string& token, float& re, float& im)
{
    re = 0;
    im = 0;

    bool hasReal = false, hasImg = false;
    size_t pos = 0;

    while (pos < token.size())
    {
        float sign = 1;

        // Read the sign
        if (token[pos] == '+' || token[pos] == '-')
        {
            if (token[pos] == '-')
                sign = -1;

            pos++;
        }
        else if (pos != 0)
        {
            return false;
        }

        // Read the number
        string digits;
        int dots = 0;

        while (pos < token.size() &&
            ((token[pos] >= '0' && token[pos] <= '9') ||
                token[pos] == '.'))
        {
            if (token[pos] == '.')
                dots++;

            digits += token[pos++];
        }

        // Reject invalid decimals
        if (dots > 1 || digits == ".")
            return false;

        // Check for imaginary part
        bool imaginary = pos < token.size() && token[pos] == 'i';

        if (imaginary)
            pos++;

        if (digits.empty() && !imaginary)
            return false;

        float value = 1;

        if (!digits.empty())
            value = static_cast<float>(atof(digits.c_str()));

        // Store imaginary part
        if (imaginary)
        {
            if (hasImg)
                return false;

            im = sign * value;
            hasImg = true;
        }
        // Store real part
        else
        {
            if (hasReal)
                return false;

            re = sign * value;
            hasReal = true;
        }
    }

    return hasReal || hasImg;
}


// Parse the entire matrix
bool matrix::parseMatrix(const string& input)
{
    // Find the beginning and end of the input
    size_t first = input.find_first_not_of(" \t\r\n");
    size_t last = input.find_last_not_of(" \t\r\n");

    // Check brackets
    if (first == string::npos || first == last ||
        input[first] != '[' || input[last] != ']')
    {
        return false;
    }

    // Remove brackets
    string body = input.substr(first + 1, last - first - 1);

    matrix result;
    size_t start = 0;

    while (true)
    {
        // Find the end of the current row
        size_t end = body.find(';', start);

        string rowText = body.substr(
            start,
            end == string::npos ? string::npos : end - start
        );

        istringstream rowStream(rowText);
        string token;
        int col = 0;

        // Each space-separated token is a new element
        while (rowStream >> token)
        {
            // Check matrix size
            if (result.rows >= 100 || col >= 100)
                return false;

            // Parse and store the element
            if (!parseElement(
                token,
                result.real[result.rows][col],
                result.img[result.rows][col]))
            {
                return false;
            }

            col++;
        }

        // Reject empty rows
        if (col == 0)
            return false;

        // Check the number of columns
        if (result.rows == 0)
        {
            result.columns = col;
        }
        else if (col != result.columns)
        {
            return false;
        }

        result.rows++;

        // Stop after the last row
        if (end == string::npos)
            break;

        start = end + 1;
    }

    // Update the original matrix only if everything is valid
    *this = result;

    return true;
}

// Round to 4 decimal places for printing
static float clean(float x)
{
    return static_cast<float>(floor(x * 10000.0 + 0.5) / 10000.0);
}

string matrix::matrixtoString() const
{
    ostringstream result;
    result << '[';

    for (int i = 0; i < rows; i++)
    {
        if (i > 0) result << ';';

        for (int j = 0; j < columns; j++)
        {
            if (j > 0) result << ' ';

            float re = clean(real[i][j]);
            float im = clean(img[i][j]);

            if (im == 0)
            {
                result << re;
                continue;
            }

            if (re != 0)
            {
                result << re;
                if (im > 0) result << '+';
            }

            if (im == -1)
                result << '-';
            else if (im != 1)
                result << im;

            result << 'i';
        }
    }

    result << ']';
    return result.str();
}

bool matrix::isSquare() const
{
    return rows == columns;
}

bool matrix::haveSameSize(const matrix& other) const
{
    return rows == other.rows && columns == other.columns;
}

matrix matrix::add(const matrix& other) const
{
    if (!haveSameSize(other))
    {
        cout << "ERROR";
        exit(0);
    }

    matrix result;
    result.rows = rows;
    result.columns = columns;

    for (int i = 0; i < rows; i++)
        for (int j = 0; j < columns; j++)
        {
            result.real[i][j] = real[i][j] + other.real[i][j];
            result.img[i][j] = img[i][j] + other.img[i][j];
        }

    return result;
}

matrix matrix::subtract(const matrix& other) const
{
    if (!haveSameSize(other))
    {
        cout << "ERROR";
        exit(0);
    }

    matrix result;
    result.rows = rows;
    result.columns = columns;

    for (int i = 0; i < rows; i++)
        for (int j = 0; j < columns; j++)
        {
            result.real[i][j] = real[i][j] - other.real[i][j];
            result.img[i][j] = img[i][j] - other.img[i][j];
        }

    return result;
}

matrix matrix::transpose() const
{
    matrix result;
    result.rows = columns;
    result.columns = rows;

    for (int i = 0; i < rows; i++)
        for (int j = 0; j < columns; j++)
        {
            result.real[j][i] = real[i][j];
            result.img[j][i] = img[i][j];
        }

    return result;
}

matrix matrix::multiply(const matrix& other) const
{
    if (columns != other.rows)
    {
        cout << "ERROR";
        exit(0);
    }

    matrix result;
    result.rows = rows;
    result.columns = other.columns;

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < other.columns; j++)
        {
            float sumReal = 0;
            float sumImg = 0;

            for (int k = 0; k < columns; k++)
            {
                // (a+bi)(c+di) = (ac-bd) + (ad+bc)i
                sumReal += real[i][k] * other.real[k][j] - img[i][k] * other.img[k][j];
                sumImg += real[i][k] * other.img[k][j] + img[i][k] * other.real[k][j];
            }

            result.real[i][j] = sumReal;
            result.img[i][j] = sumImg;
        }
    }

    return result;
}

void matrix::determinant(float& realResult, float& imgResult) const
{
    if (!isSquare())
    {
        cout << "ERROR";
        exit(0);
    }

    matrix m = *this;   // copy, so the original doesn't change
    float detReal = 1, detImg = 0;

    for (int col = 0; col < rows; col++)
    {
        // find the row with the largest value in this column
        int pivot = col;
        float best = 0;

        for (int i = col; i < rows; i++)
        {
            float size = m.real[i][col] * m.real[i][col] + m.img[i][col] * m.img[i][col];
            if (size > best)
            {
                best = size;
                pivot = i;
            }
        }

        if (best == 0)   // whole column is zero
        {
            realResult = 0;
            imgResult = 0;
            return;
        }

        // swapping two rows flips the sign
        if (pivot != col)
        {
            for (int j = 0; j < columns; j++)
            {
                float temp = m.real[col][j];
                m.real[col][j] = m.real[pivot][j];
                m.real[pivot][j] = temp;

                temp = m.img[col][j];
                m.img[col][j] = m.img[pivot][j];
                m.img[pivot][j] = temp;
            }
            detReal = -detReal;
            detImg = -detImg;
        }

        float a = m.real[col][col];
        float b = m.img[col][col];

        // det = det * pivot
        float newReal = detReal * a - detImg * b;
        detImg = detReal * b + detImg * a;
        detReal = newReal;

        // make the values below the pivot zero
        for (int i = col + 1; i < rows; i++)
        {
            // factor = m[i][col] / pivot
            float fReal = (m.real[i][col] * a + m.img[i][col] * b) / (a * a + b * b);
            float fImg = (m.img[i][col] * a - m.real[i][col] * b) / (a * a + b * b);

            for (int j = col; j < columns; j++)
            {
                float re = m.real[col][j];
                float im = m.img[col][j];

                m.real[i][j] -= fReal * re - fImg * im;
                m.img[i][j] -= fReal * im + fImg * re;
            }
        }
    }

    realResult = detReal;
    imgResult = detImg;
}

matrix matrix::inverse() const
{
    if (!isSquare())
    {
        cout << "ERROR";
        exit(0);
    }

    matrix m = *this;   // copy of the matrix
    matrix result;      // starts as zeros
    result.rows = rows;
    result.columns = columns;

    // make result the identity matrix
    for (int i = 0; i < rows; i++)
        result.real[i][i] = 1;

    for (int col = 0; col < rows; col++)
    {
        // find the row with the largest value in this column
        int pivot = col;
        float best = 0;
        for (int i = col; i < rows; i++)
        {
            float size = m.real[i][col] * m.real[i][col] + m.img[i][col] * m.img[i][col];
            if (size > best)
            {
                best = size;
                pivot = i;
            }
        }

        // no usable pivot: the matrix has no inverse
        if (best < 1e-10)
        {
            cout << "ERROR";
            exit(0);
        }

        // swap the rows in both matrices
        for (int j = 0; j < columns; j++)
        {
            float temp = m.real[col][j];
            m.real[col][j] = m.real[pivot][j];
            m.real[pivot][j] = temp;

            temp = m.img[col][j];
            m.img[col][j] = m.img[pivot][j];
            m.img[pivot][j] = temp;

            temp = result.real[col][j];
            result.real[col][j] = result.real[pivot][j];
            result.real[pivot][j] = temp;

            temp = result.img[col][j];
            result.img[col][j] = result.img[pivot][j];
            result.img[pivot][j] = temp;
        }

        // divide the pivot row by the pivot, so the pivot becomes 1
        float a = m.real[col][col];
        float b = m.img[col][col];
        float d = a * a + b * b;

        for (int j = 0; j < columns; j++)
        {
            float re = m.real[col][j];
            float im = m.img[col][j];
            m.real[col][j] = (re * a + im * b) / d;
            m.img[col][j] = (im * a - re * b) / d;

            re = result.real[col][j];
            im = result.img[col][j];
            result.real[col][j] = (re * a + im * b) / d;
            result.img[col][j] = (im * a - re * b) / d;
        }

        // make every other value in this column zero
        for (int i = 0; i < rows; i++)
        {
            if (i == col)
                continue;

            float fReal = m.real[i][col];
            float fImg = m.img[i][col];

            for (int j = 0; j < columns; j++)
            {
                m.real[i][j] -= fReal * m.real[col][j] - fImg * m.img[col][j];
                m.img[i][j] -= fReal * m.img[col][j] + fImg * m.real[col][j];

                result.real[i][j] -= fReal * result.real[col][j] - fImg * result.img[col][j];
                result.img[i][j] -= fReal * result.img[col][j] + fImg * result.real[col][j];
            }
        }
    }

    return result;
}

matrix matrix::divide(const matrix& other) const
{
    return multiply(other.inverse());
}

matrix matrix::power(int exponent) const
{
    if (!isSquare() || exponent <= 0)
    {
        cout << "ERROR";
        exit(0);
    }

    matrix result = *this;

    for (int i = 1; i < exponent; i++)
        result = result.multiply(*this);

    return result;
}