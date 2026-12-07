#include <iostream>
#include <iomanip>
#include <limits>

using namespace std;


double** allocateMatrix(int rows, int cols) {
    double** matrix = new double*[rows];
    for (int i = 0; i < rows; ++i) {
        matrix[i] = new double[cols];
    }
    return matrix;
}

void freeMatrix(double** matrix, int rows) {
    for (int i = 0; i < rows; ++i) {
        delete[] matrix[i];
    }
    delete[] matrix;
}

void inputMatrix(double** matrix, int rows, int cols) {
    cout << "Введіть елементи масиву (" << rows * cols << " дійсних чисел):\n";
    for (int i = 0; i < rows; ++i) {
        double* rowPtr = *(matrix + i);
        for (int j = 0; j < cols; ++j) {
            cin >> *(rowPtr + j);
        }
    }
}

void printMatrix(double** matrix, int rows, int cols) {
    cout << "\nМасив:\n";
    for (int i = 0; i < rows; ++i) {
        double* rowPtr = *(matrix + i);
        for (int j = 0; j < cols; ++j) {
            cout << setw(8) << *(rowPtr + j) << " ";
        }
        cout << endl;
    }
}

double sumEvenPositionsInRow(const double* rowPtr, int cols) {
    double sum = 0.0;
    for (int j = 1; j < cols; j += 2) {
        sum += *(rowPtr + j);
    }
    return sum;
}

int findMinRowNumber(double** matrix, int rows, int cols, double (*rowSumFunc)(const double*, int), double& minSumOut) {
    minSumOut = numeric_limits<double>::max();
    int minRowIndex = -1;

    cout << "\nСуми елементів на парних місцях по рядках:\n";
    for (int i = 0; i < rows; ++i) {
        const double* rowPtr = *(matrix + i);
        double evenSum = rowSumFunc(rowPtr, cols);

        cout << "Рядок " << i + 1 << ": сума = " << evenSum << endl;

        if (evenSum < minSumOut) {
            minSumOut = evenSum;
            minRowIndex = i;
        }
    }

    return (minRowIndex != -1) ? (minRowIndex + 1) : -1;
}

int main() {
    int rows = 0, cols = 0;

    cout << "Введіть кількість рядків і стовпців: ";
    cin >> rows >> cols;

    if (rows <= 0 || cols <= 0) {
        cout << "Некоректний розмір масиву!" << endl;
        return 1;
    }

    double** arr = allocateMatrix(rows, cols);

    inputMatrix(arr, rows, cols);
    printMatrix(arr, rows, cols);

    if (cols < 2) {
        cout << "\nУ масиві менше 2 стовпців — елементів на парних місцях немає." << endl;
        freeMatrix(arr, rows);
        return 0;
    }

    double (*sumFuncPtr)(const double*, int) = &sumEvenPositionsInRow;
    double minSum = 0.0;
    int minRowNumber = findMinRowNumber(arr, rows, cols, sumFuncPtr, minSum);

    cout << "\nМінімальна сума на парних місцях: " << minSum << endl;
    cout << "Номер рядка з мінімальною сумою: " << minRowNumber << endl;

    freeMatrix(arr, rows);
    return 0;
}