#pragma once

#include <iostream>
#include <vector>
using namespace std;

// Stores one non-zero element (row, column, value)
struct Triplet
{
    int row;
    int col;
    double value;
};

// Class for Sparse Matrix (triplet representation)
class SparseMatrix
{
private:
    int rows;                        // Number of rows
    int cols;                        // Number of columns
    vector<vector<double> > data;    // Copy of the original matrix
    vector<Triplet> terms;           // Non-zero elements only

public:

    // Constructor: creates a rows x cols matrix filled with zeros
    SparseMatrix(int r, int c)
    {
        rows = r;
        cols = c;
        data.resize(rows, vector<double>(cols, 0));
    }

    // Receive an existing matrix from main.cpp
    bool loadMatrix(const vector<vector<double> >& matrixData)
    {
        if (static_cast<int>(matrixData.size()) != rows)
        {
            cout << "\nRow dimensions do not match!\n";
            return false;
        }

        for (int i = 0; i < rows; i++)
        {
            if (static_cast<int>(matrixData[i].size()) != cols)
            {
                cout << "\nColumn dimensions do not match!\n";
                return false;
            }
        }

        data = matrixData;   // copy the original matrix
        terms.clear();       // remove old triplets

        cout << "\nOriginal matrix loaded successfully!\n";
        return true;
    }

    // Manual input (used only by Sparse_test.cpp)
    void inputMatrix()
    {
        cout << "\nEnter matrix elements:\n";

        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                cout << "Element [" << i + 1 << "][" << j + 1 << "]: ";

                if (!(cin >> data[i][j]))
                {
                    cout << "\nInvalid input!\n";
                    return;
                }
            }
        }
    }

    // Display the original matrix
    void displayMatrix() const
    {
        cout << "\n ORIGINAL MATRIX \n\n";

        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                cout << data[i][j] << "\t";
            }
            cout << endl;
        }
    }

    // Count the non-zero elements
    int countNonZero() const
    {
        int count = 0;

        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                if (data[i][j] != 0)
                {
                    count++;
                }
            }
        }

        return count;
    }

    // Sparse = more zeros than non-zeros
    bool isSparse() const
    {
        int total = rows * cols;
        int nonZero = countNonZero();
        int zero = total - nonZero;

        return zero > nonZero;
    }

    // Convert the matrix into triplets
    void convertToSparse()
    {
        terms.clear();

        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                if (data[i][j] != 0)
                {
                    Triplet t;
                    t.row = i;
                    t.col = j;
                    t.value = data[i][j];
                    terms.push_back(t);
                }
            }
        }
    }

    // Display matrix analysis
    void displayAnalysis() const
    {
        int total = rows * cols;
        int nonZero = countNonZero();
        int zero = total - nonZero;

        cout << "\n MATRIX ANALYSIS \n";
        cout << "Total elements: " << total << endl;
        cout << "Non-zero elements: " << nonZero << endl;
        cout << "Zero elements: " << zero << endl;

        if (isSparse())
        {
            cout << "\nThis is a Sparse Matrix.\n";
        }
        else
        {
            cout << "\nThis is NOT a Sparse Matrix.\n";
        }
    }

    // Display triplet representation
    void displayTriplets() const
    {
        cout << "\n TRIPLET REPRESENTATION \n\n";
        cout << "Row\tColumn\tValue\n";

        for (int i = 0; i < static_cast<int>(terms.size()); i++)
        {
            cout << terms[i].row + 1 << "\t"
                 << terms[i].col + 1 << "\t"
                 << terms[i].value << endl;
        }
    }

    // Run the complete sparse matrix operation
    void processSparseMatrix()
    {
        displayMatrix();
        displayAnalysis();

        if (isSparse())
        {
            convertToSparse();
            displayTriplets();
        }
        else
        {
            cout << "\nTriplet conversion is not displayed "
                 << "because this matrix is not sparse.\n";
        }
    }
};