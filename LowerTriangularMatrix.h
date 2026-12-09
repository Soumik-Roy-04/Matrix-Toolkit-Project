#pragma once

#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

// Lower Triangular Matrix
// Stores ONLY the elements on and below the main diagonal
// inside a one-dimensional array (row by row).
class LowerTriangularMatrix
{
private:
    int n;                    // Size of the square matrix (n x n)
    vector<double> elements;  // Packed storage: n(n+1)/2 values

    // Convert (i, j) into a position in the 1D array.
    // Valid only when i >= j (0-based indexes).
    int indexOf(int i, int j) const
    {
        return i * (i + 1) / 2 + j;
    }

public:

    // Constructor: all stored values start at zero
    LowerTriangularMatrix(int size)
    {
        n = size;
        elements.assign(n * (n + 1) / 2, 0.0);
    }

    // Check whether a full matrix is lower triangular
    // (square, and every element above the diagonal is zero)
    static bool isLowerTriangular(const vector<vector<double> >& m)
    {
        int rows = static_cast<int>(m.size());

        if (rows == 0 || static_cast<int>(m[0].size()) != rows)
        {
            return false;   // not square
        }

        for (int i = 0; i < rows; i++)
        {
            for (int j = i + 1; j < rows; j++)
            {
                if (m[i][j] != 0)
                {
                    return false;
                }
            }
        }

        return true;
    }

    // Copy the useful part of a full matrix into packed storage
    bool loadMatrix(const vector<vector<double> >& m)
    {
        if (!isLowerTriangular(m) || static_cast<int>(m.size()) != n)
        {
            return false;
        }

        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j <= i; j++)
            {
                elements[indexOf(i, j)] = m[i][j];
            }
        }

        return true;
    }

    // Read element (i, j) using 0-based indexes
    double get(int i, int j) const
    {
        if (i < j)
        {
            return 0;   // above the diagonal is always zero
        }

        return elements[indexOf(i, j)];
    }

    // Show the matrix in normal square form
    void displayFull() const
    {
        cout << "\n LOWER TRIANGULAR MATRIX (FULL FORM) \n\n";

        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                cout << setw(10) << get(i, j);
            }
            cout << endl;
        }
    }

    // Show the packed one-dimensional array
    void displayPacked() const
    {
        cout << "\n PACKED STORAGE (ROW BY ROW) \n\n";

        for (size_t k = 0; k < elements.size(); k++)
        {
            cout << "[" << k << "]=" << elements[k] << "  ";
        }
        cout << endl;
    }

    // Show how much memory is saved
    void displayMemory() const
    {
        int full = n * n;
        int packed = n * (n + 1) / 2;

        cout << "\n MEMORY COMPARISON \n";
        cout << "Normal matrix stores : " << full << " values\n";
        cout << "Triangular storage   : " << packed << " values\n";
        cout << "Values saved         : " << full - packed << endl;
    }
};