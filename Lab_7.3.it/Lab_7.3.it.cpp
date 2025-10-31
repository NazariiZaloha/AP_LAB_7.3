#include <iostream>
#include <iomanip>
#include <cmath>   // для abs()
using namespace std;

// --- 1. Генерація матриці
void GenerateMatrix(int** M, int rows, int cols, int minVal, int maxVal) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            M[i][j] = minVal + rand() % (maxVal - minVal + 1);
        }
    }
}

// --- 2. Виведення матриці
void PrintMatrix(int** M, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << setw(5) << M[i][j];
        }
        cout << endl;
    }
}

// --- 3. Сума елементів у стовпцях без від’ємних елементів
int SumOfColumnsWithoutNegatives(int** M, int rows, int cols) {
    int totalSum = 0;

    for (int j = 0; j < cols; j++) {
        bool hasNegative = false;
        int colSum = 0;
        for (int i = 0; i < rows; i++) {
            if (M[i][j] < 0) {
                hasNegative = true;
                break;
            }
            colSum += M[i][j];
        }
        if (!hasNegative)
            totalSum += colSum;
    }

    return totalSum;
}

// --- 4. Мінімум серед сум модулів елементів діагоналей,
//       паралельних до побічної діагоналі
void MinSumOfAbsAntiDiagonals(int** M, int rows, int cols, int& minSum) {
    bool first = true;

    // Зміщення відносно побічної діагоналі
    // Починаємо з діагоналей вище побічної
    for (int shift = -(rows - 1); shift <= (cols - 1); shift++) {
        int sum = 0;
        for (int i = 0; i < rows; i++) {
            int j = (cols - 1 - i) + shift;
            if (j >= 0 && j < cols) {
                sum += abs(M[i][j]);
            }
        }

        if (first) {
            minSum = sum;
            first = false;
        } else if (sum < minSum) {
            minSum = sum;
        }
    }
}

int main() {
    srand((unsigned)time(0));

    int k, n;
    int minVal, maxVal;

    cout << "Введіть кількість рядків k: ";
    cin >> k;
    cout << "Введіть кількість стовпців n: ";
    cin >> n;
    cout << "Введіть мінімальне значення: ";
    cin >> minVal;
    cout << "Введіть максимальне значення: ";
    cin >> maxVal;

    // --- Динамічне створення матриці
    int** M = new int* [k];
    for (int i = 0; i < k; i++)
        M[i] = new int[n];

    // --- Заповнення та виведення
    GenerateMatrix(M, k, n, minVal, maxVal);
    cout << "\nЗгенерована матриця:\n";
    PrintMatrix(M, k, n);

    // --- 1. Сума в стовпцях без від’ємних елементів
    int sumColumns = SumOfColumnsWithoutNegatives(M, k, n);
    cout << "\nСума елементів у стовпцях без від’ємних = " << sumColumns << endl;

    // --- 2. Мінімум серед сум модулів елементів діагоналей
    int minSum;
    MinSumOfAbsAntiDiagonals(M, k, n, minSum);
    cout << "Мінімум серед сум модулів діагоналей, паралельних побічній = "
         << minSum << endl;

    // --- Звільнення пам’яті
    for (int i = 0; i < k; i++)
        delete[] M[i];
    delete[] M;

    return 0;
}
