#include <iostream>
#include <vector>

template<typename T>
using Matrix = std::vector<std::vector<T>>;

template<typename T>
Matrix<T> matrix_multiply(const Matrix<T>& A, const Matrix<T>& B){
    int rowsA = A.size();
    int colsA = A[0].size();
    int rowsB = B.size();
    int colsB = B[0].size();

    if (colsA != rowsB){
        throw std::invalid_argument("Matrix dimensions incompatible for multiplication.");
    }
    
    Matrix<T> C(rowsA, std::vector<T>(colsB, 0));

    for (int i = 0; i < rowsA; ++i) {
        for (int j = 0; j < colsB; ++j) {
            for (int k = 0; k < colsA; ++k) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    return C;
}

template<typename T>
void printMatrix(const Matrix<T>& M) {
    for (const auto& row : M) {
        for (auto val : row) {
            std::cout << val << '\t';
        }
        std::cout << '\n';
    }
}


int main() {
    Matrix<double> A = {{1.5, 2, 3}, {4, 5, 6}};
    Matrix<double> B = {{10, 11}, {20, 21}, {30, 31}};

    try {
        Matrix<double> C = matrix_multiply(A, B);
        std::cout << "Result:\n";
        printMatrix(C);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
    }

    return 0;
}
