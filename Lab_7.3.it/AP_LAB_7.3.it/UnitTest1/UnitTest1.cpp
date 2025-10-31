#include "pch.h"
#include "CppUnitTest.h"
#include <iostream>
#include <iomanip>
#include <cmath>  

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;
// --- Ті самі функції, що й у головному файлі ---
void GenerateMatrix(int** M, int rows, int cols, int minVal, int maxVal) {
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            M[i][j] = minVal + rand() % (maxVal - minVal + 1);
}

void PrintMatrix(int** M, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            std::cout << M[i][j] << " ";
        std::cout << std::endl;
    }
}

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

void MinSumOfAbsAntiDiagonals(int** M, int rows, int cols, int& minSum) {
    bool first = true;
    for (int shift = -(rows - 1); shift <= (cols - 1); shift++) {
        int sum = 0;
        for (int i = 0; i < rows; i++) {
            int j = (cols - 1 - i) + shift;
            if (j >= 0 && j < cols)
                sum += abs(M[i][j]);
        }
        if (first) {
            minSum = sum;
            first = false;
        }
        else if (sum < minSum)
            minSum = sum;
    }
}

// --- Тестовий клас ---
namespace MatrixUnitTests
{
    TEST_CLASS(MatrixUnitTests)
    {
    public:

        TEST_METHOD(Test_SumOfColumnsWithoutNegatives)
        {
            const int rows = 3, cols = 3;
            int** M = new int* [rows];
            for (int i = 0; i < rows; i++) M[i] = new int[cols];

            /*
                Матриця:
                1   2   3
                4  -5   6
                7   8   9

                Стовпці:
                [1,4,7]  — без від’ємних, сума = 12
                [2,-5,8] — має від’ємний
                [3,6,9]  — без від’ємних, сума = 18
                Разом очікувана сума = 12 + 18 = 30
            */
            int data[3][3] = {
                {1, 2, 3},
                {4,-5, 6},
                {7, 8, 9}
            };
            for (int i = 0; i < rows; i++)
                for (int j = 0; j < cols; j++)
                    M[i][j] = data[i][j];

            int result = SumOfColumnsWithoutNegatives(M, rows, cols);
            Assert::AreEqual(30, result);

            for (int i = 0; i < rows; i++) delete[] M[i];
            delete[] M;
        }

        TEST_METHOD(Test_MinSumOfAbsAntiDiagonals)
        {
            const int rows = 3, cols = 3;
            int** M = new int* [rows];
            for (int i = 0; i < rows; i++) M[i] = new int[cols];

            /*
                Матриця:
                1   2   3
                4   5   6
                7   8   9

                Побічна діагональ: (0,2)(1,1)(2,0) → 3 + 5 + 7 = 15
                Паралельні:
                  shift = -2 → (2,2) = 9 → сума 9
                  shift = -1 → (1,2)(2,1) = 6+8=14
                  shift = 0 → (0,2)(1,1)(2,0)=15
                  shift = +1 → (0,1)(1,0)=6
                  shift = +2 → (0,0)=1
                Мінімум = 1
            */
            int data[3][3] = {
                {1,2,3},
                {4,5,6},
                {7,8,9}
            };
            for (int i = 0; i < rows; i++)
                for (int j = 0; j < cols; j++)
                    M[i][j] = data[i][j];

            int minSum;
            MinSumOfAbsAntiDiagonals(M, rows, cols, minSum);
            Assert::AreEqual(1, minSum);

            for (int i = 0; i < rows; i++) delete[] M[i];
            delete[] M;
        }
    };
}
