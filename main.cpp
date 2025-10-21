#include <iostream>
#include <vector>

template<typename T>
using Matrix = std::vector<std::vector<T>>;

template<typename T1, typename T2>
auto matrix_multiply(const Matrix<T1>& A, const Matrix<T2>& B){
    using ResultType = typename std::common_type<T1, T2>::type;
    int rowsA = A.size();
    int colsA = A[0].size();
    int rowsB = B.size();
    int colsB = B[0].size();

    if (colsA != rowsB){
        throw std::invalid_argument("Matrix dimensions incompatible for multiplication.");
    }
    
    Matrix<ResultType> C(rowsA, std::vector<ResultType>(colsB, ResultType{}));

    for (int i = 0; i < rowsA; ++i) {
        for (int j = 0; j < colsB; ++j) {
            for (int k = 0; k < colsA; ++k) {
                C[i][j] += static_cast<ResultType>(A[i][k]) * static_cast<ResultType>(B[k][j]);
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
    Matrix<int> A = {{1, 2, 3}, {4, 5, 6}};
    Matrix<double> B = {{10.5, 11.5}, {20.5, 21.5}, {30.5, 31.5}};

    auto C = matrix_multiply(A, B); // ResultType will be double
    std::cout << "Mixed-type matrix result (int x double):\n";
    printMatrix(C);


    return 0;
}
