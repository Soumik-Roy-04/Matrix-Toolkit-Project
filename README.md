# Special Matrix Toolkit (C++)

Data Structures course design project.

## What it does
- Basic operations: addition, subtraction, multiplication, transpose
- Additional operations: element-wise multiplication, rotations, inverse, rank
- Special matrices: sparse (triplet), upper triangular, lower triangular
- Matrix convolution with stride and padding
- A browser-based graphical interface powered by the C++ program

## How to compile and run
g++ -std=c++11 main.cpp -o matrix_toolkit
./matrix_toolkit

Choose option 5 in the menu to open the graphical interface.
Keep index.html in the same folder as the program.

## Files
- main.cpp: menus and main program
- BasicMatrixOperations.h: matrix class and operations
- SparseMatrix.h, UpperTriangularMatrix.h, LowerTriangularMatrix.h: special matrices
- Convolution.h: convolution
- WebServer.h and index.html: graphical interface
- Sparse_test.cpp: separate test for the sparse matrix class
