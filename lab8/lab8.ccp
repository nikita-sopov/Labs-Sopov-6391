#include <iostream>
#include <iomanip>

using namespace std;

// Линейный индекс: номер элемента в одномерном массиве
inline int idx(int i, int j, int cols) {
    return i * cols + j;
}

// Умножение матриц A (rowsA x colsA) и B (colsA x colsB) -> C (rowsA x colsB)
void multiplyMatrices(const double* A, const double* B, double* C,
                      int rowsA, int colsA, int colsB) {
    for (int i = 0; i < rowsA; i++)
        for (int j = 0; j < colsB; j++)
            C[idx(i, j, colsB)] = 0.0;

    for (int i = 0; i < rowsA; i++)
        for (int j = 0; j < colsB; j++)
            for (int k = 0; k < colsA; k++)
                C[idx(i, j, colsB)] += A[idx(i, k, colsA)] * B[idx(k, j, colsB)];
}

int main() {
    // ---------- Задание 7.1: умножение A (M x K) на B (K x N) ----------
    int M, K, N;
    cout << "Enter M (rows of A), K (cols of A / rows of B), N (cols of B): ";
    cin >> M >> K >> N;

    if (M <= 0 || K <= 0 || N <= 0) {
        cout << "Error: dimensions must be positive numbers." << endl;
        return 52;
    }

    double* A = new double[M * K]();
    double* B = new double[K * N]();
    double* C = new double[M * N]();

    cout << "Enter matrix A (" << M << "x" << K << "):" << endl;
    for (int i = 0; i < M; i++)
        for (int j = 0; j < K; j++)
            cin >> A[idx(i, j, K)];

    cout << "Enter matrix B (" << K << "x" << N << "):" << endl;
    for (int i = 0; i < K; i++)
        for (int j = 0; j < N; j++)
            cin >> B[idx(i, j, N)];

    multiplyMatrices(A, B, C, M, K, N);

    cout << "Matrix C = A * B (" << M << "x" << N << "):" << endl;
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++)
            cout << setw(10) << fixed << setprecision(2) << C[idx(i, j, N)];
        cout << endl;
    }

    // ---------- Задание 7.2: возведение квадратной матрицы в степень ----------
    int S;
    cout << "Enter size of square matrix (S): ";
    cin >> S;

    if (S <= 0) {
        cout << "Error: size must be positive." << endl;
        delete[] A; delete[] B; delete[] C;
        return 1;
    }

    double* P = new double[S * S]();
    cout << "Enter square matrix (" << S << "x" << S << "):" << endl;
    for (int i = 0; i < S; i++)
        for (int j = 0; j < S; j++)
            cin >> P[idx(i, j, S)];

    int n;
    cout << "Enter a positive integer power n: ";
    cin >> n;

    if (n < 1) {
        cout << "The power must be a positive integer" << endl;
        delete[] A; delete[] B; delete[] C; delete[] P;
        return 52;
    }

    // result — копия P
    double* result = new double[S * S];
    for (int p = 0; p < S * S; p++)
        result[p] = P[p];

    // возведение в степень
    for (int power = 2; power <= n; power++) {
        double* temp = new double[S * S]();
        multiplyMatrices(result, P, temp, S, S, S);
        delete[] result;
        result = temp;
    }

    cout << "Resulting matrix P^" << n << ":" << endl;
    for (int i = 0; i < S; i++) {
        for (int j = 0; j < S; j++)
            cout << setw(10) << fixed << setprecision(2) << result[idx(i, j, S)];
        cout << endl;
    }

    delete[] A; delete[] B; delete[] C;
    delete[] P; delete[] result;

    return 0;
}
