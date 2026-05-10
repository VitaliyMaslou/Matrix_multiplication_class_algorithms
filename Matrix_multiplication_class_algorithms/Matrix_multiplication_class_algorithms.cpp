#include <iostream>
#include <vector>
#include <chrono>
#include "MatrixGenerator.h"
#include "EigenMatrixMultiplier.h"

// Функция для вывода матрицы на экран
void printMatrix(const std::vector<std::vector<int>>& matrix, const std::string& name) {
    if (matrix.empty()) return;

    std::cout << "\n" << name << " (" << matrix.size() << "x" << matrix[0].size() << "):\n";

    // Если матрица больше 10x10, показываем только размер
    if (matrix.size() > 10 || matrix[0].size() > 10) {
        std::cout << "[Матрица слишком велика]\n";
        return;
    }

    for (const auto& row : matrix) {
        for (int val : row) {
            std::cout << val << "\t";
        }
        std::cout << "\n";
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    int rows, cols;

    std::cout << "Количество строк: ";
    std::cin >> rows;
    std::cout << "Количество столбцов: ";
    std::cin >> cols;

    // Генерация матриц
    MatrixGenerator generator;
    MatrixPair matrices = generator.generateMatrices(rows, cols);

    // Вывод матриц
    std::cout << "\nСгенерированные матрицы\n";
    printMatrix(matrices.A, "Матрица A");
    printMatrix(matrices.B, "Матрица B");

    // Тестируем Eigen
    std::cout << "\n=== Умножение через Eigen ===\n";

    auto start = std::chrono::high_resolution_clock::now();
    auto result = EigenMatrixMultiplier::multiply(matrices.A, matrices.B);
    auto end = std::chrono::high_resolution_clock::now();

    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    double seconds = duration.count() / 1000000.0;

    std::cout << "Время выполнения: " << seconds << " секунд\n";
    std::cout << "Операций в секунду: " << (seconds > 0 ? 1.0 / seconds : 0) << "\n";
    
    printMatrix(result, "Результат (Eigen)");
    
    std::cout << "\nНажмите Enter для выхода...";
    std::cin.ignore();
    std::cin.get();
    return 0;
}