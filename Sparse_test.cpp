#include <iostream>
#include "SparseMatrix.h"
using namespace std;

int main()
{
    int r, c;

    cout << " SPARSE MATRIX PROGRAM\n";

    cout << "\nEnter number of rows: ";
    cin >> r;

    cout << "Enter number of columns: ";
    cin >> c;

    if (r <= 0 || c <= 0)
    {
        cout << "\nInvalid matrix dimensions!\n";
        return 0;
    }

    SparseMatrix S(r, c);

    S.inputMatrix();
    S.processSparseMatrix();

    return 0;
}