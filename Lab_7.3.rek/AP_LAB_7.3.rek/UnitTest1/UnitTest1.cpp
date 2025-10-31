#include "pch.h"
#include "CppUnitTest.h"
#include <iostream>
#include <iomanip>
#include <cmath>
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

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
namespace MatrixRecursiveTest
{
    TEST_CLASS(MatrixRecursiveTest)
    {
    public:

        TEST_METHOD(Test_ColumnHasNegative)
        {
            int rows = 3, cols = 3;
            int** M = new int* [rows];
            for (int i = 0; i < rows; i++) M[i] = new int[cols];

            int data[3][3] = {
                { 1, -2, 3 },
                { 4,  5, 6 },
                { 7,  8, 9 }
            };

            for (int i = 0; i < rows; i++)
                for (int j = 0; j < cols; j++)
                    M[i][j] = data[i][j];

            Assert::IsTrue(ColumnHasNegative(M, 0, 1, rows));  // Стовпець 1 містить -2
            Assert::IsFalse(ColumnHasNegative(M, 0, 0, rows)); // Стовпець 0 — без від’ємних

            for (int i = 0; i < rows; i++) delete[] M[i];
            delete[] M;
        }

        TEST_METHOD(Test_ColumnSum)
        {
            int rows = 3, cols = 3;
            int** M = new int* [rows];
            for (int i = 0; i < rows; i++) M[i] = new int[cols];

            int data[3][3] = {
                { 1, 2, 3 },
                { 4, 5, 6 },
                { 7, 8, 9 }
            };

            for (int i = 0; i < rows; i++)
                for (int j = 0; j < cols; j++)
                    M[i][j] = data[i][j];

            int sumCol0 = ColumnSum(M, 0, 0, rows);
            int sumCol2 = ColumnSum(M, 0, 2, rows);

            Assert::AreEqual(12, sumCol0); // 1 + 4 + 7 = 12
            Assert::AreEqual(18, sumCol2); // 3 + 6 + 9 = 18

            for (int i = 0; i < rows; i++) delete[] M[i];
            delete[] M;
        }

        TEST_METHOD(Test_SumOfColumnsWithoutNegativesRecursive)
        {
            int rows = 3, cols = 3;
            int** M = new int* [rows];
            for (int i = 0; i < rows; i++) M[i] = new int[cols];

            int data[3][3] = {
                { 1, -2, 3 },
                { 4,  5, 6 },
                { 7,  8, 9 }
            };

            for (int i = 0; i < rows; i++)
                for (int j = 0; j < cols; j++)
                    M[i][j] = data[i][j];

            // Стовпець 1 має -2 → пропускаємо, інші два — без від’ємних
            // Сума = (1+4+7) + (3+6+9) = 12 + 18 = 30
            int result = SumOfColumnsWithoutNegativesRecursive(M, 0, rows, cols);
            Assert::AreEqual(30, result);

            for (int i = 0; i < rows; i++) delete[] M[i];
            delete[] M;
        }

        TEST_METHOD(Test_MinSumOfAbsAntiDiagonalsRecursive)
        {
            int rows = 3, cols = 3;
            int** M = new int* [rows];
            for (int i = 0; i < rows; i++) M[i] = new int[cols];

            int data[3][3] = {
                { 1, -2, 3 },
                { 4,  5, -6 },
                { -7, 8, 9 }
            };

            for (int i = 0; i < rows; i++)
                for (int j = 0; j < cols; j++)
                    M[i][j] = data[i][j];

            int minSum;
            bool first = true;
            MinSumOfAbsAntiDiagonalsRecursive(M, rows, cols, -(rows - 1), (cols - 1), minSum, first);

            // Обчислення вручну:
            // Побічна діагональ: 3 + 5 + 7 = 15
            // Паралельні: { -2 + (-6) = 8 }, { 4 + 8 = 12 }, { 1 = 1 }, { 9 = 9 }
            // Мінімум серед них = 1
            Assert::AreEqual(1, minSum);

            for (int i = 0; i < rows; i++) delete[] M[i];
            delete[] M;
        }
    };
}
