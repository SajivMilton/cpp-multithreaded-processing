#include <iostream>
#include <thread>
#include <vector>

void multiply(int start, int end, std::vector<std::vector<int>> &A,
              std::vector<std::vector<int>> &B, std::vector<std::vector<int>> &C) {
    int n = A.size();
    for(int i = start; i < end; i++) {
        for(int j = 0; j < n; j++) {
            C[i][j] = 0;
            for(int k = 0; k < n; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

int main() {
    int n = 3;
    std::vector<std::vector<int>> A(n, std::vector<int>(n, 1));
    std::vector<std::vector<int>> B(n, std::vector<int>(n, 2));
    std::vector<std::vector<int>> C(n, std::vector<int>(n, 0));

    std::thread t1(multiply, 0, n/2, std::ref(A), std::ref(B), std::ref(C));
    std::thread t2(multiply, n/2, n, std::ref(A), std::ref(B), std::ref(C));

    t1.join();
    t2.join();

    std::cout << "Result Matrix:\n";
    for (auto &row : C) {
        for (auto &val : row) std::cout << val << " ";
        std::cout << std::endl;
    }
    return 0;
}