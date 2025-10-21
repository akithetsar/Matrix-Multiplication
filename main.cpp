#include <iostream>

int main() {
    //matrix[rowN][colN]
    int A[2][3] = {{1, 2, 3}, {4, 5, 6}};
    int B[3][2] = {{10, 11}, {20, 21}, {30, 31}};
    int C[2][2];
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j){
            C[i][j] = 0;
            for (int k = 0; k < 3; ++k) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    std::cout << C[0][0] << " | " << C[0][1] << '\n';
    std::cout << C[1][0] << " | " << C[1][1] << '\n';

    return 0;
}
