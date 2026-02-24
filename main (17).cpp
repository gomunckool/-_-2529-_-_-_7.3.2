#include <iostream>
#include <iomanip>
#include <ctime>
#include <algorithm>

using namespace std;

// --- Допоміжні функції створення та виводу ---
void CreateRow(int** a, const int rowNo, const int n, const int Low, const int High, int colNo) {
    a[rowNo][colNo] = Low + rand() % (High - Low + 1);
    if (colNo < n - 1) CreateRow(a, rowNo, n, Low, High, colNo + 1);
}

void CreateRows(int** a, const int k, const int n, const int Low, const int High, int rowNo) {
    CreateRow(a, rowNo, n, Low, High, 0);
    if (rowNo < k - 1) CreateRows(a, k, n, Low, High, rowNo + 1);
}

void PrintRow(int** a, const int rowNo, const int n, int colNo) {
    cout << setw(5) << a[rowNo][colNo];
    if (colNo < n - 1) PrintRow(a, rowNo, n, colNo + 1);
    else cout << endl;
}

void PrintRows(int** a, const int k, const int n, int rowNo) {
    PrintRow(a, rowNo, n, 0);
    if (rowNo < k - 1) PrintRows(a, k, n, rowNo + 1);
}

// --- Завдання 1: Добуток елементів у рядках без від’ємних чисел ---

// Перевіряє, чи є в рядку від'ємні числа (рекурсивно)
bool HasNoNegative(int* row, const int n, int colNo) {
    if (row[colNo] < 0) return false;
    if (colNo < n - 1) return HasNoNegative(row, n, colNo + 1);
    return true;
}

// Рахує добуток у рядку (рекурсивно)
long long GetRowProduct(int* row, const int n, int colNo) {
    if (colNo == n - 1) return row[colNo];
    return row[colNo] * GetRowProduct(row, n, colNo + 1);
}

// Функція обходу рядків для обчислення добутків
void SolvePart1(int** a, const int k, const int n, int rowNo, bool& found) {
    if (rowNo < k) {
        if (HasNoNegative(a[rowNo], n, 0)) {
            cout << "Рядок " << rowNo << ": добуток = " << GetRowProduct(a[rowNo], n, 0) << endl;
            found = true;
        }
        SolvePart1(a, k, n, rowNo + 1, found);
    }
}

// --- Завдання 2: Максимум серед сум діагоналей ---

// Обчислює суму однієї діагоналі (рекурсивно)
int SumDiagonal(int** a, const int k, const int n, int r, int c) {
    if (r >= k || c >= n) return 0;
    return a[r][c] + SumDiagonal(a, k, n, r + 1, c + 1);
}

// Обхід діагоналей нижче головної (по першому стовпцю)
void MaxSumBelow(int** a, const int k, const int n, int rowNo, int& maxSum) {
    if (rowNo < k) {
        int currentSum = SumDiagonal(a, k, n, rowNo, 0);
        if (currentSum > maxSum) maxSum = currentSum;
        MaxSumBelow(a, k, n, rowNo + 1, maxSum);
    }
}

// Обхід діагоналей вище головної (по першому рядку)
void MaxSumAbove(int** a, const int k, const int n, int colNo, int& maxSum) {
    if (colNo < n) {
        int currentSum = SumDiagonal(a, k, n, 0, colNo);
        if (currentSum > maxSum) maxSum = currentSum;
        MaxSumAbove(a, k, n, colNo + 1, maxSum);
    }
}

int main() {
    srand((unsigned)time(NULL));
    int k, n;
    cout << "k (рядків) = "; cin >> k;
    cout << "n (стовпців) = "; cin >> n;

    int** a = new int*[k];
    for (int i = 0; i < k; i++) a[i] = new int[n];

    CreateRows(a, k, n, -2, 10, 0); // Діапазон від -2 до 10
    PrintRows(a, k, n, 0);

    // Завдання 1
    cout << "--- Завдання 1: Добутки в рядках без від'ємних елементів ---" << endl;
    bool found = false;
    SolvePart1(a, k, n, 0, found);
    if (!found) cout << "Немає рядків без від'ємних елементів." << endl;

    // Завдання 2
    cout << "\n--- Завдання 2: Максимум сум діагоналей ---" << endl;
    // Початкове значення - сума головної діагоналі
    int maxDiagonalSum = SumDiagonal(a, k, n, 0, 0); 
    MaxSumBelow(a, k, n, 1, maxDiagonalSum); // паралельні нижче
    MaxSumAbove(a, k, n, 1, maxDiagonalSum); // паралельні вище
    cout << "Максимальна сума діагоналей: " << maxDiagonalSum << endl;

    for (int i = 0; i < k; i++) delete[] a[i];
    delete[] a;
    return 0;
}