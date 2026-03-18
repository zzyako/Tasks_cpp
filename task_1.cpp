#include <iostream>
#include <limits>

using namespace std;

int** createMatrix(int n, int m) {
    int** a = new int*[n];
    try {
        for (int i = 0; i < n; ++i) a[i] = new int[m];
    } catch (...) {
        for (int i = 0; i < n; ++i) delete[] a[i];
        delete[] a;
        throw;
    }
    return a;
}

void deleteMatrix(int** a, int n) {
    for (int i = 0; i < n; ++i) delete[] a[i];
    delete[] a;
}

void inputMatrix(int** a, int n, int m) {
    cout << "Введите элементы матрицы (" << n << "x" << m << "):\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            cout << "a[" << i << "][" << j << "] = ";
            cin >> a[i][j];
        }
    }
}

void printMatrix(int** a, int n, int m) {
    cout << "\nМатрица:\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            cout << a[i][j] << "\t";
        }
        cout << "\n";
    }
}

int* rowsWithGlobalMin(int** a, int n, int m, int& count, int& globalMin) {
    globalMin = numeric_limits<int>::max();

    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            if (a[i][j] < globalMin) globalMin = a[i][j];

    bool* hasMin = new bool[n];
    for (int i = 0; i < n; ++i) hasMin[i] = false;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (a[i][j] == globalMin) {
                hasMin[i] = true;
                break;
            }
        }
    }

    count = 0;
    for (int i = 0; i < n; ++i) if (hasMin[i]) ++count;

    int* rows = new int[count];
    int k = 0;
    for (int i = 0; i < n; ++i) {
        if (hasMin[i]) rows[k++] = i;
    }

    delete[] hasMin;
    return rows;
}

int main() {
    setlocale(LC_ALL, "");

    int n, m;
    cout << "Введите количество строк n: ";
    cin >> n;
    cout << "Введите количество столбцов m: ";
    cin >> m;

    if (n <= 0 || m <= 0) {
        cout << "Ошибка: размеры матрицы должны быть положительными.\n";
        return 1;
    }

    int** a = nullptr;
    try {
        a = createMatrix(n, m);
        inputMatrix(a, n, m);
        printMatrix(a, n, m);

        int count = 0;
        int globalMin = 0;
        int* rows = rowsWithGlobalMin(a, n, m, count, globalMin);

        cout << "\nГлобальный минимум матрицы = " << globalMin << "\n";
        cout << "Номера строк, содержащих минимальные элементы: ";

        for (int i = 0; i < count; ++i) {
            cout << (rows[i] + 1);
            if (i + 1 < count) cout << ", ";
        }
        cout << "\n";

        delete[] rows;
        deleteMatrix(a, n);
    } catch (...) {
        if (a) deleteMatrix(a, n);
        cout << "Произошла ошибка при работе с памятью.\n";
        return 1;
    }

    return 0;
}