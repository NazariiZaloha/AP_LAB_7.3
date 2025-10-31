#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

// --- Рекурсивна генерація матриці
void GenerateMatrixRecursive(int** M, int i, int j, int rows, int cols, int minVal, int maxVal) {
    if (i == rows) return;
    if (j == cols) {
        GenerateMatrixRecursive(M, i + 1, 0, rows, cols, minVal, maxVal);
        return;
    }

    M[i][j] = minVal + rand() % (maxVal - minVal + 1);
    GenerateMatrixRecursive(M, i, j + 1, rows, cols, minVal, maxVal);
}

// --- Рекурсивне виведення матриці
void PrintMatrixRecursive(int** M, int i, int j, int rows, int cols) {
    if (i == rows) return;
    if (j == cols) {
        cout << endl;
        PrintMatrixRecursive(M, i + 1, 0, rows, cols);
        return;
    }

    cout << setw(5) << M[i][j];
    PrintMatrixRecursive(M, i, j + 1, rows, cols);
}

// --- Допоміжна функція: чи має стовпець від’ємний елемент (рекурсивно)
bool ColumnHasNegative(int** M, int i, int col, int rows) {
    if (i == rows) return false;
    if (M[i][col] < 0) return true;
    return ColumnHasNegative(M, i + 1, col, rows);
}

// --- Рекурсивна сума елементів у стовпці
int ColumnSum(int** M, int i, int col, int rows) {
    if (i == rows) return 0;
    return M[i][col] + ColumnSum(M, i + 1, col, rows);
}

// --- Основна функція для підрахунку суми у стовпцях без від’ємних
int SumOfColumnsWithoutNegativesRecursive(int** M, int col, int rows, int cols) {
    if (col == cols) return 0;

    if (ColumnHasNegative(M, 0, col, rows))
        return SumOfColumnsWithoutNegativesRecursive(M, col + 1, rows, cols);
    else
        return ColumnSum(M, 0, col, rows) + SumOfColumnsWithoutNegativesRecursive(M, col + 1, rows, cols);
}

// --- Рекурсивна обробка діагоналей, паралельних побічній
void MinSumOfAbsAntiDiagonalsRecursive(int** M, int rows, int cols, int shift, int maxShift, int& minSum, bool& first) {
    if (shift > maxShift) return;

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
    }
    else if (sum < minSum) {
        minSum = sum;
    }

    MinSumOfAbsAntiDiagonalsRecursive(M, rows, cols, shift + 1, maxShift, minSum, first);
}

// --- Головна програма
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

    // --- Рекурсивне заповнення та виведення
    GenerateMatrixRecursive(M, 0, 0, k, n, minVal, maxVal);

    cout << "\nЗгенерована матриця:\n";
    PrintMatrixRecursive(M, 0, 0, k, n);

    // --- 1. Сума елементів у стовпцях без від’ємних
    int sumCols = SumOfColumnsWithoutNegativesRecursive(M, 0, k, n);
    cout << "\nСума елементів у стовпцях без від’ємних = " << sumCols << endl;

    // --- 2. Мінімум серед сум модулів елементів діагоналей
    int minSum;
    bool first = true;
    MinSumOfAbsAntiDiagonalsRecursive(M, k, n, -(k - 1), (n - 1), minSum, first);
    cout << "Мінімум серед сум модулів діагоналей, паралельних побічній = " << minSum << endl;

    // --- Звільнення пам’яті
    for (int i = 0; i < k; i++)
        delete[] M[i];
    delete[] M;

    return 0;
}
