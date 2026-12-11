#include <array>
#include <fstream>
#include <iostream>

// ---------- Ч1: sizeof массива ----------
void part1() {
    std::cout << "=== Ч1: sizeof массива ===\n";
    int arr[5] = {10, 20, 30, 40, 50};
    std::cout << "sizeof(arr)    = " << sizeof(arr) << " байт\n";
    std::cout << "sizeof(arr[0]) = " << sizeof(arr[0]) << " байт\n";
    std::cout << "Элементов: " << sizeof(arr) / sizeof(arr[0]) << "\n\n";
}

// ---------- Ч2: array-to-pointer decay ----------
void printSizeAsPointer(const int* arr, int size) {
    std::cout << "Внутри функции sizeof(arr) = " << sizeof(arr)
              << " байт (это размер указателя, не массива!)\n";
    std::cout << "Переданный size = " << size << ", элементов реально: " << size << "\n";
}

void part2() {
    std::cout << "=== Ч2: array decay ===\n";
    int arr[5] = {1, 2, 3, 4, 5};
    std::cout << "В main sizeof(arr) = " << sizeof(arr) << " байт\n";
    printSizeAsPointer(arr, 5);
    std::cout << "\n";
}

// ---------- Ч3: двумерный массив + вариант 11 ----------
// Вариант 11: найти строку с максимальной суммой элементов
void part3() {
    std::cout << "=== Ч3: матрица, строка с максимальной суммой (вариант 11) ===\n";
    const int N = 3; // строк
    const int M = 4; // столбцов
    int matrix[N][M] = {
        { 1,  2,  3,  4},
        {10, 20, 30, 40},
        { 5,  5,  5,  5}
    };

    std::cout << "Матрица " << N << "x" << M << ":\n";
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            std::cout << matrix[i][j] << "\t";
        }
        std::cout << "\n";
    }

    int bestRow = 0;
    long bestSum = 0;
    for (int j = 0; j < M; ++j) bestSum += matrix[0][j];

    for (int i = 1; i < N; ++i) {
        long sum = 0;
        for (int j = 0; j < M; ++j) sum += matrix[i][j];
        if (sum > bestSum) {
            bestSum = sum;
            bestRow = i;
        }
    }

    std::cout << "Строка с максимальной суммой: " << bestRow
              << " (сумма = " << bestSum << ")\n\n";
}

// ---------- Ч4: выход за границы — только в README (см. README.md) ----------
// В активном коде этот пример НЕ вызывается.

// ---------- Ч5: std::array + range-based for ----------
void part5() {
    std::cout << "=== Ч5: std::array ===\n";
    std::array<int, 5> arr = {10, 20, 30, 40, 50};

    std::cout << "arr.size() = " << arr.size() << " элементов\n";
    std::cout << "sizeof(arr) = " << sizeof(arr) << " байт\n";
    std::cout << "sizeof(arr[0]) = " << sizeof(arr[0]) << " байт\n";
    std::cout << "Элементы (range-based for): ";
    for (auto x : arr) std::cout << x << " ";
    std::cout << "\n\n";
}

// ---------- Ч6: файловый ввод-вывод ----------
void part6() {
    std::cout << "=== Ч6: файловый ввод-вывод ===\n";

    const char* inName  = "input.txt";
    const char* outName = "output.txt";

    std::ifstream in(inName);
    if (!in) {
        std::cerr << "Не удалось открыть " << inName << "\n";
        return;
    }

    int n = 0, m = 0;
    in >> n >> m;
    if (!in || n <= 0 || m <= 0 || n > 100 || m > 100) {
        std::cerr << "Некорректные размеры матрицы во входном файле\n";
        return;
    }

    // Читаем матрицу в std::array фиксированного максимума
    const int MAXN = 100, MAXM = 100;
    int matrix[MAXN][MAXM] = {};
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            in >> matrix[i][j];

    int bestRow = 0;
    long bestSum = 0;
    for (int j = 0; j < m; ++j) bestSum += matrix[0][j];
    for (int i = 1; i < n; ++i) {
        long sum = 0;
        for (int j = 0; j < m; ++j) sum += matrix[i][j];
        if (sum > bestSum) { bestSum = sum; bestRow = i; }
    }

    std::ofstream out(outName);
    if (!out) {
        std::cerr << "Не удалось открыть " << outName << " для записи\n";
        return;
    }

    out << "Матрица " << n << "x" << m << ":\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) out << matrix[i][j] << " ";
        out << "\n";
    }
    out << "Строка с максимальной суммой: " << bestRow
        << " (сумма = " << bestSum << ")\n";

    in.close();
    out.close();

    std::cout << "Результат записан в " << outName << "\n";
}

int main() {
    part1();
    part2();
    part3();
    part5();
    part6();
    return 0;
}