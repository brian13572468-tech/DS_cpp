#include <iostream>
#include <cstring>   // For std::memcpy
#include <stdexcept> // For std::invalid_argument

class Matrix {
public:
    // Constructor: allocate 1D array on the heap to represent 2D matrix
    Matrix(int r, int c) : row(r), col(c) {
        m = new int[row * col];
    }

    // Destructor: free allocated memory to prevent memory leaks
    ~Matrix() {
        delete[] m;
    }

    // Copy Constructor: Deep copy implementation
    Matrix(const Matrix &rhs) : row(rhs.row), col(rhs.col) {
        m = new int[row * col];
        std::memcpy(m, rhs.m, sizeof(int) * row * col);
    }

    // Copy Assignment Operator: Deep copy and prevent memory leaks
    Matrix &operator=(const Matrix &rhs) {
        if (this != &rhs) {
            delete[] m; // Free old memory
            row = rhs.row;
            col = rhs.col;
            m = new int[row * col]; // Allocate new memory
            std::memcpy(m, rhs.m, sizeof(int) * row * col);
        }
        return *this;
    }

    int getRow() const { return row; }
    int getCol() const { return col; }

    // Subscript Operator: Returns a pointer to the start of row i (Row-Major)
    int *operator[](int i) { return m + i * col; }
    const int *operator[](int i) const { return m + i * col; }

    // Matrix Addition: O(n^2)
    Matrix operator+(const Matrix &rhs) const {
        if (row != rhs.row || col != rhs.col) {
            throw std::invalid_argument("Matrix dimensions must match for addition");
        }
        Matrix result(row, col);
        for (int i = 0; i < row; ++i) {
            for (int j = 0; j < col; ++j) {
                result[i][j] = (*this)[i][j] + rhs[i][j];
            }
        }
        return result;
    }

    // Matrix Subtraction: O(n^2)
    Matrix operator-(const Matrix &rhs) const {
        if (row != rhs.row || col != rhs.col) {
            throw std::invalid_argument("Matrix dimensions must match for subtraction");
        }
        Matrix result(row, col);
        for (int i = 0; i < row; ++i) {
            for (int j = 0; j < col; ++j) {
                result[i][j] = (*this)[i][j] - rhs[i][j];
            }
        }
        return result;
    }

    // Matrix Multiplication: O(n^3)
    Matrix operator*(const Matrix &rhs) const {
        if (col != rhs.row) {
            throw std::invalid_argument("Matrix dimensions incompatible for multiplication");
        }
        Matrix result(row, rhs.getCol());
        for (int i = 0; i < row; ++i) {
            for (int j = 0; j < rhs.getCol(); ++j) {
                result[i][j] = 0;
                for (int k = 0; k < col; ++k) {
                    result[i][j] += (*this)[i][k] * rhs[k][j];
                }
            }
        }
        return result;
    }

    // Matrix Transpose: O(n^2)
    Matrix transpose() const {
        Matrix result(col, row);
        for (int i = 0; i < row; ++i) {
            for (int j = 0; j < col; ++j) {
                result[j][i] = (*this)[i][j];
            }
        }
        return result;
    }

    // Helper function to print the matrix to terminal
    void print() const {
        for (int i = 0; i < row; ++i) {
            for (int j = 0; j < col; ++j) {
                std::cout << (*this)[i][j] << "\t";
            }
            std::cout << std::endl;
        }
        std::cout << std::endl;
    }

private:
    int *m; // Pointer to the flattened 1D array
    int row, col;
};

int main() {
    // Initialize Matrix A (2x3)
    Matrix A(2, 3);
    A[0][0] = 1; A[0][1] = 2; A[0][2] = 3;
    A[1][0] = 4; A[1][1] = 5; A[1][2] = 6;
    std::cout << "Matrix A (2x3):" << std::endl;
    A.print();

    // Initialize Matrix B (2x3)
    Matrix B(2, 3);
    B[0][0] = 7;  B[0][1] = 8;  B[0][2] = 9;
    B[1][0] = 10; B[1][1] = 11; B[1][2] = 12;
    std::cout << "Matrix B (2x3):" << std::endl;
    B.print();

    // Test Matrix Addition: A + B
    Matrix C_add = A + B;
    std::cout << "Matrix A + B (2x3):" << std::endl;
    C_add.print();

    // Test Matrix Subtraction: A - B
    Matrix C_sub = A - B;
    std::cout << "Matrix A - B (2x3):" << std::endl;
    C_sub.print();

    // Initialize Matrix D (3x2) for Multiplication
    Matrix D(3, 2);
    D[0][0] = 1; D[0][1] = 2;
    D[1][0] = 3; D[1][1] = 4;
    D[2][0] = 5; D[2][1] = 6;
    std::cout << "Matrix D (3x2):" << std::endl;
    D.print();

    // Test Matrix Multiplication: A * D
    // (2x3) * (3x2) should yield a (2x2) matrix
    Matrix C_mul = A * D;
    std::cout << "Matrix A * D (2x2):" << std::endl;
    C_mul.print();

    // Test Matrix Transpose: A^T
    // (2x3) should transpose to (3x2)
    Matrix A_trans = A.transpose();
    std::cout << "Matrix A Transposed (3x2):" << std::endl;
    A_trans.print();

    return 0;
}