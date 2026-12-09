#include <iostream>
#include <vector>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <limits>
#include <string>
#include "SparseMatrix.h"
#include "UpperTriangularMatrix.h"
#include "LowerTriangularMatrix.h"
#include "Convolution.h"
#include <sstream>
#include "WebServer.h"
using namespace std;


//  PART A : THE MATRIX CLASS

class matrix
{
private:
    int rows;
    int cols;
    vector<vector<double> > data;

public:

    //Constructors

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

    //Getter functions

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

    //Input and display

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

    // Basic operations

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

    //Rotations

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

    //Inverse (Gauss-Jordan)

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

    //Rank (Gaussian elimination)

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

};   



//  PART B : INTEGRATION FUNCTION  (OUTSIDE the class)

// Connects the normal matrix class with the SparseMatrix class.
void sparseMatrixOperation(const matrix& A)
{
    // 1. Create SparseMatrix with the same size as A
    SparseMatrix S(A.getRows(), A.getCols());

    // 2. Copy A's data into S
    if (S.loadMatrix(A.getData()))
    {
        // 3. Analyze, convert and display
        S.processSparseMatrix();
    }
}


// ============================================================
//  PART B2 : UPPER TRIANGULAR INTEGRATION FUNCTION
// ============================================================
void upperTriangularOperation(const matrix& A)
{
    // The matrix must be square
    if (A.getRows() != A.getCols())
    {
        cout << "\nUpper triangular storage is not possible!\n";
        cout << "The matrix must be square.\n";
        return;
    }

    // Every element below the diagonal must be zero
    if (!UpperTriangularMatrix::isUpperTriangular(A.getData()))
    {
        cout << "\nThis is NOT an upper triangular matrix.\n";
        cout << "Some elements below the main diagonal are non-zero.\n";
        return;
    }

    UpperTriangularMatrix U(A.getRows());
    U.loadMatrix(A.getData());

    cout << "\nThis IS an upper triangular matrix.\n";
    U.displayFull();
    U.displayPacked();
    U.displayMemory();
}


// ============================================================
//  PART B3 : LOWER TRIANGULAR INTEGRATION FUNCTION
// ============================================================
void lowerTriangularOperation(const matrix& A)
{
    // The matrix must be square
    if (A.getRows() != A.getCols())
    {
        cout << "\nLower triangular storage is not possible!\n";
        cout << "The matrix must be square.\n";
        return;
    }

    // Every element above the diagonal must be zero
    if (!LowerTriangularMatrix::isLowerTriangular(A.getData()))
    {
        cout << "\nThis is NOT a lower triangular matrix.\n";
        cout << "Some elements above the main diagonal are non-zero.\n";
        return;
    }

    LowerTriangularMatrix L(A.getRows());
    L.loadMatrix(A.getData());

    cout << "\nThis IS a lower triangular matrix.\n";
    L.displayFull();
    L.displayPacked();
    L.displayMemory();
}


// ============================================================
//  PART B4 : CONVOLUTION INTEGRATION FUNCTION
// ============================================================
// Matrix A is the large matrix. The kernel, stride and padding
// are entered here.
void convolutionOperation(const matrix& A)
{
    int kr, kc, stride, padding;

    // ----- Kernel size -----
    cout << "\nEnter the Number of Rows and Columns of the Kernel: ";

    if (!(cin >> kr >> kc) || kr <= 0 || kc <= 0)
    {
        cout << "\nInvalid kernel dimensions!\n";
        return;
    }

    // ----- Kernel values (re-use the matrix class for input) -----
    matrix Kernel(kr, kc);

    cout << "\nEnter the Elements of the Kernel:\n";

    if (!Kernel.User_input())
    {
        return;
    }

    cout << "\nKernel:";
    Kernel.display();

    // ----- Parameters -----
    cout << "\nEnter Stride (1 or more): ";

    if (!(cin >> stride))
    {
        cout << "\nInvalid stride!\n";
        return;
    }

    cout << "Enter Padding (0 or more): ";

    if (!(cin >> padding))
    {
        cout << "\nInvalid padding!\n";
        return;
    }

    // ----- Validate -----
    if (!Convolution::isValid(A.getRows(), A.getCols(),
                              kr, kc, stride, padding))
    {
        return;
    }

    // ----- Compute and show -----
    vector<vector<double> > result =
        Convolution::compute(A.getData(), Kernel.getData(), stride, padding);

    cout << "\nStride = " << stride << ", Padding = " << padding << endl;
    cout << "Output size: " << result.size() << " x "
         << result[0].size() << endl;

    Convolution::display(result, "CONVOLUTION RESULT");
}


// ============================================================
//  PART C : USER INTERFACE HELPERS
// ============================================================

const int MAX_SIZE = 50;    // largest matrix dimension we accept

// Remove a bad input line and reset the input stream
void clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Ask for a menu choice between low and high.
// Keeps asking until the user types a valid number.
// Returns -1 if the input has ended (Ctrl+D / end of file).
int readChoice(int low, int high)
{
    int choice;

    while (true)
    {
        cout << "\nEnter Your Choice: ";

        if (cin >> choice)
        {
            if (choice >= low && choice <= high)
            {
                return choice;
            }

            cout << "Invalid choice! Please enter a number from "
                 << low << " to " << high << ".\n";
        }
        else
        {
            if (cin.eof())
            {
                return -1;
            }

            cout << "Invalid input! Please enter a number.\n";
            clearInput();
        }
    }
}

// Ask for the size and the elements of a matrix.
// Returns false if anything is invalid.
bool readMatrix(matrix& M, const string& name)
{
    int r, c;

    cout << "\nEnter the Number of Rows and Columns of Matrix "
         << name << ": ";

    if (!(cin >> r >> c))
    {
        cout << "\nInvalid Matrix Dimensions!\n";
        clearInput();
        return false;
    }

    if (r <= 0 || c <= 0)
    {
        cout << "\nMatrix dimensions must be positive!\n";
        return false;
    }

    if (r > MAX_SIZE || c > MAX_SIZE)
    {
        cout << "\nMatrix dimensions cannot be larger than "
             << MAX_SIZE << "!\n";
        return false;
    }

    M = matrix(r, c);

    cout << "\nEnter the Elements of Matrix " << name << ":\n";

    if (!M.User_input())
    {
        clearInput();
        return false;
    }

    cout << "\nMatrix " << name << ":";
    M.display();

    return true;
}

// Read two matrices (used by operations that need A and B)
bool readTwoMatrices(matrix& A, matrix& B)
{
    if (!readMatrix(A, "A"))
        return false;

    if (!readMatrix(B, "B"))
        return false;

    return true;
}


// ============================================================
//  PART D : SUB-MENUS
// ============================================================

// ---------- 1. Basic Matrix Operations ----------
void basicOperations()
{
    cout << "\n===== BASIC MATRIX OPERATIONS =====\n";
    cout << "\n1. Matrix Addition";
    cout << "\n2. Matrix Subtraction";
    cout << "\n3. Matrix Multiplication";
    cout << "\n4. Matrix Transpose";
    cout << "\n5. Back to Main Menu";

    int choice = readChoice(1, 5);

    if (choice == -1 || choice == 5)
        return;

    matrix A, B, C;

    if (choice == 4)
    {
        if (!readMatrix(A, "A"))
            return;

        C = A.transpose();
        cout << "\nResult of Matrix Transpose (A^T):\n";
        C.display();
        return;
    }

    // Choices 1, 2, 3 need two matrices
    if (!readTwoMatrices(A, B))
        return;

    if (choice == 1)
    {
        if (A.getRows() != B.getRows() || A.getCols() != B.getCols())
        {
            cout << "\nMatrix Addition Is Not Possible!\n";
            cout << "Both matrices must have the same dimensions.\n";
            return;
        }

        C = A.add(B);
        cout << "\nResult of Matrix Addition (A + B):\n";
    }
    else if (choice == 2)
    {
        if (A.getRows() != B.getRows() || A.getCols() != B.getCols())
        {
            cout << "\nMatrix Subtraction Is Not Possible!\n";
            cout << "Both matrices must have the same dimensions.\n";
            return;
        }

        C = A.subtract(B);
        cout << "\nResult of Matrix Subtraction (A - B):\n";
    }
    else
    {
        if (A.getCols() != B.getRows())
        {
            cout << "\nMatrix Multiplication Is Not Possible!\n";
            cout << "Columns of A must equal rows of B.\n";
            return;
        }

        C = A.multiply(B);
        cout << "\nResult of Matrix Multiplication (A x B):\n";
    }

    C.display();
}

// ---------- 2. Additional Matrix Operations ----------
void additionalOperations()
{
    cout << "\n===== ADDITIONAL MATRIX OPERATIONS =====\n";
    cout << "\n1. Element-wise Multiplication";
    cout << "\n2. Rotate 90 Degrees Clockwise";
    cout << "\n3. Rotate 180 Degrees Clockwise";
    cout << "\n4. Rotate 270 Degrees Clockwise";
    cout << "\n5. Inverse of a Matrix";
    cout << "\n6. Rank of a Matrix";
    cout << "\n7. Back to Main Menu";

    int choice = readChoice(1, 7);

    if (choice == -1 || choice == 7)
        return;

    matrix A, B, C;

    if (choice == 1)
    {
        if (!readTwoMatrices(A, B))
            return;

        if (A.getRows() != B.getRows() || A.getCols() != B.getCols())
        {
            cout << "\nElement-wise Multiplication Is Not Possible!\n";
            cout << "Both matrices must have the same dimensions.\n";
            return;
        }

        C = A.elementWiseMultiply(B);
        cout << "\nResult of Element-wise Multiplication (A o B):\n";
        C.display();
        return;
    }

    // Choices 2 to 6 need only Matrix A
    if (!readMatrix(A, "A"))
        return;

    if (choice == 2)
    {
        C = A.rotate90Clockwise();
        cout << "\nMatrix After 90 Degrees Clockwise Rotation:\n";
        C.display();
    }
    else if (choice == 3)
    {
        C = A.rotate180();
        cout << "\nMatrix After 180 Degrees Clockwise Rotation:\n";
        C.display();
    }
    else if (choice == 4)
    {
        C = A.rotate270Clockwise();
        cout << "\nMatrix After 270 Degrees Clockwise Rotation:\n";
        C.display();
    }
    else if (choice == 5)
    {
        if (A.getRows() != A.getCols())
        {
            cout << "\nInverse is not possible!\n";
            cout << "The matrix must be square.\n";
            return;
        }

        C = matrix(A.getRows(), A.getCols());

        if (A.inverse(C))
        {
            cout << "\nInverse of Matrix A:\n";
            C.display();
        }
        else
        {
            cout << "\nInverse does not exist!\n";
            cout << "The matrix is singular.\n";
        }
    }
    else
    {
        cout << "\nRank of Matrix A = " << A.calculateRank() << endl;
    }
}

// ---------- 3. Special Matrix Representations ----------
void specialRepresentations()
{
    cout << "\n===== SPECIAL MATRIX REPRESENTATIONS =====\n";
    cout << "\n1. Sparse Matrix (Triplet Representation)";
    cout << "\n2. Upper Triangular Matrix";
    cout << "\n3. Lower Triangular Matrix";
    cout << "\n4. Back to Main Menu";

    int choice = readChoice(1, 4);

    if (choice == -1 || choice == 4)
        return;

    matrix A;

    if (!readMatrix(A, "A"))
        return;

    if (choice == 1)
    {
        cout << "\n========== SPARSE MATRIX OPERATION ==========\n";
        sparseMatrixOperation(A);
    }
    else if (choice == 2)
    {
        cout << "\n========== UPPER TRIANGULAR MATRIX ==========\n";
        upperTriangularOperation(A);
    }
    else
    {
        cout << "\n========== LOWER TRIANGULAR MATRIX ==========\n";
        lowerTriangularOperation(A);
    }
}

// ---------- 4. Matrix Convolution ----------
void convolutionMenu()
{
    cout << "\n========== MATRIX CONVOLUTION ==========\n";

    matrix A;

    if (!readMatrix(A, "A"))
        return;

    convolutionOperation(A);
}


// ============================================================
//  PART D2 : GRAPHICAL INTERFACE (WEB PAGE) SUPPORT
// ============================================================
// The web page sends the typed values as plain text.
// We put that text into cin (like a user typing), run the SAME
// menu function that the terminal uses, and collect everything
// that it prints. The page then shows that text.
string runForWebPage(int menu, const string& input)
{
    istringstream fakeInput(input);
    ostringstream capturedOutput;

    // Redirect cin and cout
    streambuf* oldInput = cin.rdbuf(fakeInput.rdbuf());
    streambuf* oldOutput = cout.rdbuf(capturedOutput.rdbuf());
    cin.clear();

    if (menu == 1)
        basicOperations();
    else if (menu == 2)
        additionalOperations();
    else if (menu == 3)
        specialRepresentations();
    else if (menu == 4)
        convolutionMenu();

    // Put cin and cout back to normal
    cin.clear();
    cin.rdbuf(oldInput);
    cout.rdbuf(oldOutput);

    return capturedOutput.str();
}


// ============================================================
//  PART E : MAIN PROGRAM  (main menu loop)
// ============================================================
int main(int argc, char* argv[])
{
    // Start directly with the graphical interface:  ./matrix_toolkit gui
    if (argc > 1 && string(argv[1]) == "gui")
    {
        runWebServer(runForWebPage);
        return 0;
    }

    while (true)
    {
        cout << "\n========== SPECIAL MATRIX TOOLKIT ==========\n";
        cout << "\n1. Basic Matrix Operations";
        cout << "\n2. Additional Matrix Operations";
        cout << "\n3. Special Matrix Representations";
        cout << "\n4. Matrix Convolution";
        cout << "\n5. Graphical Interface (Web Page)";
        cout << "\n6. Exit";

        int choice = readChoice(1, 6);

        if (choice == -1 || choice == 6)
        {
            cout << "\nThank you for using the Special Matrix Toolkit!\n";
            break;
        }

        if (choice == 1)
            basicOperations();
        else if (choice == 2)
            additionalOperations();
        else if (choice == 3)
            specialRepresentations();
        else if (choice == 4)
            convolutionMenu();
        else
            runWebServer(runForWebPage);

        // If an operation stopped because of bad input,
        // clean the input stream before showing the menu again.
        if (cin.fail())
        {
            if (cin.eof())
                break;

            clearInput();
        }
    }

    return 0;
}
