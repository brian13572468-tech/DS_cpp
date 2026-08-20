#include <iostream>
#include <vector>
#include <tuple>
#include <stdexcept>
#include <cmath>

class SparseMatrix {
public:
    // Constructor: Initialize matrix dimensions
    SparseMatrix(int row, int col) : _row(row), _col(col) {}

    int getRow() const { return _row; }
    int getCol() const { return _col; }

    // Getter operator(): Retrieve value at (i, j) -> O(n)
    int operator()(int i, int j) const {
        _checkIndexAndThrow(i, j);
        // Linear search through the sparse data list
        for (const auto &[row, col, val] : _data) {
            if (row == i && col == j) return val;
        }
        return 0; // Return 0 if the element is not explicitly stored
    }

    // Setter: Keep elements sorted in Row-Major order -> O(n)
    void set(int i, int j, int value) {
        _checkIndexAndThrow(i, j);
        auto it = _data.begin();
        for (; it != _data.end(); ++it) {
            auto &[row, col, val] = *it;
            // Row-major sorting comparison
            if (row > i || (row == i && col > j)) break;
            
            if (row == i && col == j) {
                if (value == 0) {
                    _data.erase(it); // Erase entry if value is updated to 0
                } else {
                    val = value;     // Update existing non-zero value
                }
                return;
            }
        }
        // If not found and value is non-zero, insert it at the correct sorted position
        if (value != 0) {
            _data.insert(it, std::make_tuple(i, j, value));
        }
    }

    // Matrix Addition: O((n+m)^2) using current basic setter
    SparseMatrix operator+(const SparseMatrix &rhs) const {
        if (_row != rhs._row || _col != rhs._col) {
            throw std::invalid_argument("Matrices dimensions do not match");
        }
        SparseMatrix result(_row, _col);
        // Copy lhs elements
        for (const auto &[i, j, val] : _data) result.set(i, j, val);
        // Add rhs elements
        for (const auto &[i, j, val] : rhs._data) result.set(i, j, result(i, j) + val);
        return result;
    }

    // Unary Minus (Negation): O(n)
    SparseMatrix operator-() const {
        SparseMatrix result(_row, _col);
        for (const auto &[i, j, val] : _data) result.set(i, j, -val);
        return result;
    }

    // Matrix Subtraction: O((n+m)^2)
    SparseMatrix operator-(const SparseMatrix &rhs) const {
        return *this + (-rhs); // Implemented as A + (-B)
    }

    // Matrix Multiplication: O(n * m * col) basic implementation
    // (Corrected mathematical index logic for multiplication)
    SparseMatrix operator*(const SparseMatrix &rhs) const {
        if (_col != rhs._row) {
            throw std::invalid_argument("Matrices dimensions do not match for multiplication");
        }
        SparseMatrix result(_row, rhs._col);
        // For each non-zero element in Left Matrix: A(i, j) = val
        for (const auto &[i, j, val] : _data) {
            // Multiply with Right Matrix row j: B(j, k)
            for (int k = 0; k < rhs._col; ++k) {
                int rhs_val = rhs(j, k); // Fetch right hand value at row j, col k
                if (rhs_val != 0) {
                    result.set(i, k, result(i, k) + val * rhs_val);
                }
            }
        }
        return result;
    }

    // Matrix Transpose: O(n^2)
    SparseMatrix transpose() const {
        SparseMatrix result(_col, _row);
        for (const auto &[i, j, val] : _data) result.set(j, i, val);
        return result;
    }

    // Helper function to print the matrix to terminal (fully expanded view)
    void print() const {
        for (int i = 0; i < _row; ++i) {
            for (int j = 0; j < _col; ++j) {
                std::cout << (*this)(i, j) << "\t";
            }
            std::cout << std::endl;
        }
        std::cout << std::endl;
    }

    // Helper function to print only stored non-zero elements
    void printRawData() const {
        std::cout << "Stored Elements: ";
        for (const auto &[r, c, val] : _data) {
            std::cout << "(" << r << "," << c << ")=" << val << "  ";
        }
        std::cout << std::endl << std::endl;
    }

private:
    void _checkIndexAndThrow(int i, int j) const {
        if (i < 0 || i >= _row || j < 0 || j >= _col)
            throw std::out_of_range("Index out of bounds");
    }

private:
    // Stored as tuples of {row, col, value} in Row-Major order
    std::vector<std::tuple<int, int, int>> _data;
    int _row, _col;
};

int main() {
    // Initialize Matrix A (3x3 Sparse)
    // 15   0   22
    //  0  11    0
    //  0   0   -6
    SparseMatrix A(3, 3);
    A.set(0, 0, 15);
    A.set(0, 2, 22);
    A.set(1, 1, 11);
    A.set(2, 2, -6);
    std::cout << "--- Matrix A (3x3 Sparse) ---" << std::endl;
    A.print();
    A.printRawData();

    // Initialize Matrix B (3x3 Sparse)
    // -5   0    0
    //  0   0    3
    //  0   0   28
    SparseMatrix B(3, 3);
    B.set(0, 0, -5);
    B.set(1, 2, 3);
    B.set(2, 2, 28);
    std::cout << "--- Matrix B (3x3 Sparse) ---" << std::endl;
    B.print();
    B.printRawData();

    // Test Addition (A + B)
    SparseMatrix C_add = A + B;
    std::cout << "--- Matrix A + B ---" << std::endl;
    C_add.print();

    // Test Subtraction (A - B)
    SparseMatrix C_sub = A - B;
    std::cout << "--- Matrix A - B ---" << std::endl;
    C_sub.print();

    // Test Transpose (A^T)
    SparseMatrix A_trans = A.transpose();
    std::cout << "--- Matrix A Transposed ---" << std::endl;
    A_trans.print();

    // Test Multiplication (A * B)
    SparseMatrix C_mul = A * B;
    std::cout << "--- Matrix A * B ---" << std::endl;
    C_mul.print();

    return 0;
}