#include <iostream>
#include <iomanip>
#include <cmath>  
using namespace std;


void GenerateMatrix(int** M, int rows, int cols, int minVal, int maxVal) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            M[i][j] = minVal + rand() % (maxVal - minVal + 1);
        }
    }
}


void PrintMatrix(int** M, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << setw(5) << M[i][j];
        }
        cout << endl;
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
    }
}

int main() {
    srand((unsigned)time(0));

    int k, n;
    int minVal, maxVal;

    cout << "¬вед≥ть к≥льк≥сть р€дк≥в k: ";
    cin >> k;
    cout << "¬вед≥ть к≥льк≥сть стовпц≥в n: ";
    cin >> n;
    cout << "¬вед≥ть м≥н≥мальне значенн€: ";
    cin >> minVal;
    cout << "¬вед≥ть максимальне значенн€: ";
    cin >> maxVal;

   
    int** M = new int* [k];
    for (int i = 0; i < k; i++)
        M[i] = new int[n];

    GenerateMatrix(M, k, n, minVal, maxVal);
    cout << "\n«генерована матриц€:\n";
    PrintMatrix(M, k, n);

    
    int sumColumns = SumOfColumnsWithoutNegatives(M, k, n);
    cout << "\n—ума елемент≥в у стовпц€х без в≥дТЇмних = " << sumColumns << endl;

    
    int minSum;
    MinSumOfAbsAntiDiagonals(M, k, n, minSum);
    cout << "ћ≥н≥мум серед сум модул≥в д≥агоналей, паралельних поб≥чн≥й = "
        << minSum << endl;

    
    for (int i = 0; i < k; i++)
        delete[] M[i];
    delete[] M;

    return 0;
}
