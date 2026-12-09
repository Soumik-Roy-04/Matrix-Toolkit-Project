SPECIAL MATRIX TOOLKIT (terminal + graphical interface)

Files in this folder (keep them together):
  main.cpp                  main program (matrix class, menus, main)
  WebServer.h               small web server (graphical interface)
  index.html                the web page (buttons, grids, colours)
  SparseMatrix.h            sparse matrix (triplet)
  UpperTriangularMatrix.h   upper triangular matrix
  LowerTriangularMatrix.h   lower triangular matrix
  Convolution.h             convolution
  .clangd                   tells VS Code to read the code as modern C++

Compile (in the terminal, inside this folder):
  g++ -std=c++11 main.cpp -o matrix_toolkit

Run with the graphical page:
  ./matrix_toolkit gui

Run the normal terminal menu:
  ./matrix_toolkit
  (choose 5 to open the graphical page)
