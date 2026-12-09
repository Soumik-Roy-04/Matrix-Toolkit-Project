#pragma once

#include <iostream>
#include <vector>
#include <iomanip>
#include <cmath>
#include <algorithm>
using namespace std;

// ============================================================
//  Matrix.h
//  The matrix class and its operations, moved here from
//  main.cpp. The code is exactly the same as before.
// ============================================================

// ============================================================
//  PART A : THE MATRIX CLASS
// ============================================================
class matrix
{
private:
    int rows;
    int cols;
    vector<vector<double> > data;

public:

    // ---------- Constructors ----------

    // Default constructor (empty 0 x 0 matrix)
    matrix()
    {
        rows = 0;
        cols = 0;
    }

    // Parameterized constructor (r x c matrix filled with zeros)
    matrix(int r, int c)
    {
        rows = r;
        cols = c;
        data = vector<vector<double> >(rows, vector<double>(cols, 0.0));
    }

    // ---------- Getter functions ----------

    int getRows() const { return rows; }
    int getCols() const { return cols; }

    // Old names kept so nothing else breaks
    int getRow() const { return rows; }
    int getCol() const { return cols; }

    // Gives SparseMatrix read-only access to the data
    const vector<vector<double> >& getData() const
    {
        return data;
    }

    // ---------- Input and display ----------

    bool User_input()
    {
        cout << "\nEnter matrix elements:\n\n";

        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                cout << "Elements [" << i + 1 << "][" << j + 1 << "] : ";

                if (!(cin >> data[i][j]))
                {
                    cout << "Invalid Input!\n";
                    return false;
                }
            }
        }

        return true;
    }

    void display() const
    {
        cout << "\nMatrix:\n\n";

        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                cout << setw(10) << data[i][j];
            }
            cout << endl;
        }
    }

    // ---------- Basic operations ----------

    matrix add(const matrix& other) const
    {
        matrix result(rows, cols);

        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                result.data[i][j] = data[i][j] + other.data[i][j];

        return result;
    }

    matrix subtract(const matrix& other) const
    {
        matrix result(rows, cols);

        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                result.data[i][j] = data[i][j] - other.data[i][j];

        return result;
    }

    matrix multiply(const matrix& other) const
    {
        matrix result(rows, other.cols);

        for (int i = 0; i < rows; i++)
            for (int j = 0; j < other.cols; j++)
                for (int k = 0; k < cols; k++)
                    result.data[i][j] += data[i][k] * other.data[k][j];

        return result;
    }

    matrix transpose() const
    {
        matrix result(cols, rows);

        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                result.data[j][i] = data[i][j];

        return result;
    }

    // Result has the SAME size as the inputs (rows x cols)
    matrix elementWiseMultiply(const matrix& other) const
    {
        matrix result(rows, cols);

        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                result.data[i][j] = data[i][j] * other.data[i][j];

        return result;
    }

    // ---------- Rotations ----------

    matrix rotate90Clockwise() const
    {
        matrix result(cols, rows);

        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                result.data[j][rows - 1 - i] = data[i][j];

        return result;
    }

    matrix rotate180() const
    {
        matrix result(rows, cols);

        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                result.data[i][j] = data[rows - 1 - i][cols - 1 - j];

        return result;
    }

    matrix rotate270Clockwise() const
    {
        matrix result(cols, rows);

        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                result.data[cols - 1 - j][i] = data[i][j];

        return result;
    }

    // ---------- Inverse (Gauss-Jordan) ----------

    bool inverse(matrix& result) const
    {
        if (rows != cols)
            return false;

        int n = rows;

        // Build augmented matrix [A | I]
        matrix aug(n, 2 * n);

        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                aug.data[i][j] = data[i][j];
                aug.data[i][j + n] = (i == j) ? 1 : 0;
            }
        }

        for (int i = 0; i < n; i++)
        {
            // Find a row with a non-zero pivot
            int pivotRow = i;

            for (int j = i; j < n; j++)
            {
                if (fabs(aug.data[j][i]) > 1e-9)
                {
                    pivotRow = j;
                    break;
                }
            }

            // No pivot -> matrix is singular
            if (fabs(aug.data[pivotRow][i]) < 1e-9)
                return false;

            // Swap rows if needed
            if (pivotRow != i)
                swap(aug.data[i], aug.data[pivotRow]);

            // Make the pivot equal to 1
            double pivot = aug.data[i][i];
            for (int j = 0; j < 2 * n; j++)
                aug.data[i][j] /= pivot;

            // Make every other value in this column zero
            for (int j = 0; j < n; j++)
            {
                if (j != i)
                {
                    double factor = aug.data[j][i];
                    for (int k = 0; k < 2 * n; k++)
                        aug.data[j][k] -= factor * aug.data[i][k];
                }
            }
        }

        // Right half is the inverse
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                result.data[i][j] = aug.data[i][j + n];

        return true;
    }

    // ---------- Rank (Gaussian elimination) ----------

    int calculateRank() const
    {
        vector<vector<double> > temp = data;
        int rank = 0;

        for (int col = 0; col < cols && rank < rows; col++)
        {
            // Row with the largest absolute value in this column
            int pivot = rank;
            for (int i = rank + 1; i < rows; i++)
            {
                if (fabs(temp[i][col]) > fabs(temp[pivot][col]))
                    pivot = i;
            }

            if (fabs(temp[pivot][col]) < 1e-9)
                continue;

            swap(temp[pivot], temp[rank]);

            // Eliminate values below the pivot
            for (int i = rank + 1; i < rows; i++)
            {
                double factor = temp[i][col] / temp[rank][col];
                for (int j = col; j < cols; j++)
                    temp[i][j] -= factor * temp[rank][j];
            }

            rank++;
        }

        return rank;
    }

};   // <<< END OF class matrix  (everything above is INSIDE the class)