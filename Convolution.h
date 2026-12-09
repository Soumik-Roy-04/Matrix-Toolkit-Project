#pragma once

#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

// Matrix Convolution
// A small matrix (kernel) slides over a large matrix.
// At every position: multiply matching elements and add them up.
// Supports stride (step size) and zero padding (border of zeros).

class Convolution
{
public:

    // Size of the output in ONE direction
    // inputSize = H or W, kernelSize = KH or KW
    //   output = (inputSize + 2*padding - kernelSize) / stride + 1

    static int outputSize(int inputSize, int kernelSize, int stride, int padding)
    {
        return (inputSize + 2 * padding - kernelSize) / stride + 1;
    }

    // Check that stride, padding and kernel size are acceptable
    static bool isValid(int H, int W, int KH, int KW, int stride, int padding)
    {
        if (stride < 1)
        {
            cout << "\nStride must be at least 1!\n";
            return false;
        }

        if (padding < 0)
        {
            cout << "\nPadding cannot be negative!\n";
            return false;
        }

        if (KH > H + 2 * padding || KW > W + 2 * padding)
        {
            cout << "\nKernel is larger than the (padded) matrix!\n";
            return false;
        }

        return true;
    }

    // Build the padded matrix: the original in the middle,
    // a border of zeros of width "padding" around it.

    static vector<vector<double> > addPadding(
        const vector<vector<double> >& A, int padding)
    {
        int H = static_cast<int>(A.size());
        int W = static_cast<int>(A[0].size());

        vector<vector<double> > P(H + 2 * padding,
                                  vector<double>(W + 2 * padding, 0.0));

        for (int i = 0; i < H; i++)
        {
            for (int j = 0; j < W; j++)
            {
                P[i + padding][j + padding] = A[i][j];
            }
        }

        return P;
    }

    // Main convolution function

    static vector<vector<double> > compute(
        const vector<vector<double> >& A,
        const vector<vector<double> >& K,
        int stride, int padding)
    {
        // Step 1: add padding

        vector<vector<double> > P = addPadding(A, padding);

        int PH = static_cast<int>(P.size());      // padded height
        int PW = static_cast<int>(P[0].size());   // padded width
        int KH = static_cast<int>(K.size());
        int KW = static_cast<int>(K[0].size());

        // Step 2: output size
        int outRows = (PH - KH) / stride + 1;
        int outCols = (PW - KW) / stride + 1;

        vector<vector<double> > result(outRows, vector<double>(outCols, 0.0));

        // Step 3: slide the kernel

        for (int r = 0; r < outRows; r++)
        {
            for (int c = 0; c < outCols; c++)
            {
                double sum = 0;

                // Multiply matching elements and add

                for (int i = 0; i < KH; i++)
                {
                    for (int j = 0; j < KW; j++)
                    {
                        sum += P[r * stride + i][c * stride + j] * K[i][j];
                    }
                }

                result[r][c] = sum;
            }
        }

        return result;
    }

    // Display any matrix stored as vector<vector<double> >
    
    static void display(const vector<vector<double> >& M, const string& title)
    {
        cout << "\n" << title << "\n\n";

        for (size_t i = 0; i < M.size(); i++)
        {
            for (size_t j = 0; j < M[i].size(); j++)
            {
                cout << setw(10) << M[i][j];
            }
            cout << endl;
        }
    }
};