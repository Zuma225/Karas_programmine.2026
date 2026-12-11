#include <array>
#include <fstream>
#include <iostream>


// Ч2: функция обязательна по заданию — демонстрирует array-to-pointer decay
void printSizeAsPointer(const int* arr, int size) {
    std::cout << "Внутри функции sizeof(arr) = " << sizeof(arr)
              << " байт (это размер указателя, не массива!)\n";
    std::cout << "Переданный size = " << size << "\n";
}

int main() {

    system("chcp 65001 > nul");


    // ===================== Ч1: sizeof массива =====================
    std::cout << "=== Ч1: sizeof массива ===\n";
    int arr1[5] = {10, 20, 30, 40, 50};
    std::cout << "sizeof(arr)    = " << sizeof(arr1) << " байт\n";
    std::cout << "sizeof(arr[0]) = " << sizeof(arr1[0]) << " байт\n";
    std::cout << "Элементов: " << sizeof(arr1) / sizeof(arr1[0]) << "\n\n";

    // ===================== Ч2: array-to-pointer decay =====================
    std::cout << "=== Ч2: array decay ===\n";
    int arr2[5] = {1, 2, 3, 4, 5};
    std::cout << "В main sizeof(arr) = " << sizeof(arr2) << " байт\n";
    printSizeAsPointer(arr2, 5);
    std::cout << "\n";

    // ============ Ч3: двумерный массив + вариант 11 ============
    // Вариант 11: найти строку с максимальной суммой элементов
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

    // ===================== Ч5: std::array + range-based for =====================
    std::cout << "=== Ч5: std::array ===\n";
    std::array<int, 5> arr5 = {10, 20, 30, 40, 50};

    std::cout << "arr.size()     = " << arr5.size() << " элементов\n";
    std::cout << "sizeof(arr)    = " << sizeof(arr5) << " байт\n";
    std::cout << "sizeof(arr[0]) = " << sizeof(arr5[0]) << " байт\n";
    std::cout << "Элементы (range-based for): ";
    for (auto x : arr5) std::cout << x << " ";
    std::cout << "\n\n";

    // ===================== Ч6: файловый ввод-вывод =====================
    std::cout << "=== Ч6: файловый ввод-вывод ===\n";

    const char* inName  = "input.txt";
    const char* outName = "output.txt";

    std::ifstream in(inName);
    if (!in) {
        std::cerr << "Не удалось открыть " << inName << "\n";
    } else {
        int n = 0, m = 0;
        in >> n >> m;
        if (!in || n <= 0 || m <= 0 || n > 100 || m > 100) {
            std::cerr << "Некорректные размеры матрицы во входном файле\n";
        } else {
            const int MAXN = 100, MAXM = 100;
            int mat[MAXN][MAXM] = {};
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < m; ++j)
                    in >> mat[i][j];

            int bestRowF = 0;
            long bestSumF = 0;
            for (int j = 0; j < m; ++j) bestSumF += mat[0][j];
            for (int i = 1; i < n; ++i) {
                long sum = 0;
                for (int j = 0; j < m; ++j) sum += mat[i][j];
                if (sum > bestSumF) { bestSumF = sum; bestRowF = i; }
            }

            std::ofstream out(outName);
            if (!out) {
                std::cerr << "Не удалось открыть " << outName << " для записи\n";
            } else {
                out << "Матрица " << n << "x" << m << ":\n";
                for (int i = 0; i < n; ++i) {
                    for (int j = 0; j < m; ++j) out << mat[i][j] << " ";
                    out << "\n";
                }
                out << "Строка с максимальной суммой: " << bestRowF
                    << " (сумма = " << bestSumF << ")\n";
                out.close();
                std::cout << "Результат записан в " << outName << "\n";
            }
        }
        in.close();
    }

    return 0;
}