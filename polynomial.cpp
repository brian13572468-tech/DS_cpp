#include <iostream>
#include <array>
#include <stdexcept>

class Polynomial {
public:
    static constexpr int DEGREE_MAX = 100;

    // Constructor: initialize degree to 0 and all coefficients to 0
    Polynomial() : n(0), coeff{0} {}

    int degree() const { return n; }

    int getCoeff(int i) const { return coeff.at(i); }

    void setCoeff(int i, int value) {
        coeff.at(i) = value;
        if (i > n) n = i; // Update degree if a higher term is set
        // If the highest term is set to 0, dynamically reduce the degree n
        if (i == n && value == 0) {
            while (n > 0 && coeff[n] == 0) --n;
        }
    }

    // Addition Operator: O(n)
    Polynomial operator+(const Polynomial &rhs) const {
        Polynomial result;
        // Determine the temporary max degree to loop through
        int max_degree = std::max(this->n, rhs.n);
        for (int i = 0; i <= max_degree; ++i) {
            result.setCoeff(i, this->getCoeff(i) + rhs.getCoeff(i));
        }
        return result;
    }

    // Subtraction Operator: O(n)
    Polynomial operator-(const Polynomial &rhs) const {
        Polynomial result;
        int max_degree = std::max(this->n, rhs.n);
        for (int i = 0; i <= max_degree; ++i) {
            result.setCoeff(i, this->getCoeff(i) - rhs.getCoeff(i));
        }
        return result;
    }

    // Multiplication Operator: O(n^2)
    Polynomial operator*(const Polynomial &rhs) const {
        Polynomial result;
        for (int i = 0; i <= this->n; ++i) {
            for (int j = 0; j <= rhs.n; ++j) {
                int current_val = result.getCoeff(i + j);
                int multiplied_val = this->getCoeff(i) * rhs.getCoeff(j);
                result.setCoeff(i + j, current_val + multiplied_val);
            }
        }
        return result;
    }

    // Horner's Method Evaluation: O(n)
    int evaluate(int x) const {
        int result = 0;
        for (int i = n; i >= 0; --i) {
            result = result * x + this->getCoeff(i);
        }
        return result;
    }

    // Differentiation: O(n)
    Polynomial differentiate() const {
        Polynomial result;
        if (n == 0) return result; // Derivative of a constant is 0
        for (int i = 1; i <= n; ++i) {
            result.setCoeff(i - 1, i * this->getCoeff(i));
        }
        return result;
    }

    // Helper function to print the polynomial nicely
    void print() const {
        bool first = true;
        for (int i = n; i >= 0; --i) {
            int c = getCoeff(i);
            if (c == 0) continue;
            if (!first && c > 0) std::cout << " + ";
            if (c < 0) std::cout << " - ";
            if (std::abs(c) != 1 || i == 0) std::cout << std::abs(c);
            if (i > 0) std::cout << "x";
            if (i > 1) std::cout << "^" << i;
            first = false;
        }
        if (first) std::cout << "0";
        std::cout << std::endl;
    }

private:
    int n; // Current highest degree
    std::array<int, DEGREE_MAX> coeff; // Array storing coefficients
};

int main() {
    // Poly1: 4x^3 - 5x + 3
    Polynomial p1;
    p1.setCoeff(3, 4);
    p1.setCoeff(1, -5);
    p1.setCoeff(0, 3);
    std::cout << "Polynomial 1: " << p1.degree() << " degree polynomial: ";
    p1.print();

    // Poly2: 2x^2 + 4x
    Polynomial p2;
    p2.setCoeff(2, 2);
    p2.setCoeff(1, 4);
    std::cout << "Polynomial 2: ";
    p2.print();

    // Test Operator +
    Polynomial p_add = p1 + p2;
    std::cout << "Poly1 + Poly2: ";
    p_add.print();

    // Test Operator -
    Polynomial p_sub = p1 - p2;
    std::cout << "Poly1 - Poly2: ";
    p_sub.print();

    // Test Operator *
    Polynomial p_mul = p1 * p2;
    std::cout << "Poly1 * Poly2: ";
    p_mul.print();

    // Test Evaluation (Let x = 2 for Poly1 -> 4(8) - 5(2) + 3 = 32 - 10 + 3 = 25)
    int x_val = 2;
    std::cout << "Evaluate Poly1 at x = " << x_val << ": " << p1.evaluate(x_val) << std::endl;

    // Test Differentiation (d/dx of Poly1 -> 12x^2 - 5)
    Polynomial p_diff = p1.differentiate();
    std::cout << "Derivative of Poly1: ";
    p_diff.print();

    return 0;
}