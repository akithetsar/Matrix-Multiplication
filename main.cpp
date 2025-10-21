#include <iostream>
#include <vector>
#include <future>

template<typename T>
using Matrix = std::vector<std::vector<T>>;


template<typename T1, typename T2>
auto row_col_multiply(const std::vector<T1>& row, const Matrix<T2>& B, size_t col_index) {
    using ResultType = typename std::common_type<T1, T2>::type;

    if (row.size() != B.size()) {
        throw std::invalid_argument("Row length must match number of rows in matrix for dot product.");
    }

    ResultType sum = ResultType{};
    for (size_t i = 0; i < row.size(); ++i) {

        sum += static_cast<ResultType>(row[i]) * static_cast<ResultType>(B[i][col_index]);
    }

    return sum;
}

template<typename T1, typename T2>
auto matrix_multiply(const Matrix<T1>& A, const Matrix<T2>& B) {
    using ResultType = typename std::common_type<T1, T2>::type;

    int rowsA = A.size();
    int colsA = A[0].size();
    int rowsB = B.size();
    int colsB = B[0].size();

    if (colsA != rowsB) {
        throw std::invalid_argument("Matrix dimensions incompatible for multiplication.");
    }

    Matrix<ResultType> C(rowsA, std::vector<ResultType>(colsB, ResultType{}));
    std::vector<std::future<ResultType>> futures;
    for (int i = 0; i < rowsA; ++i) {
        for (int j = 0; j < colsB; ++j) {
            futures.push_back(std::async(std::launch::async, row_col_multiply<T1, T2>, std::cref(A[i]), std::cref(B), j));
        }
    }

     int idx = 0;
     for (int i = 0; i < rowsA; ++i) {
         for (int j = 0; j < colsB; ++j) {
             C[i][j] = futures[idx++].get();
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
