#pragma once
#include <vector>
#include <random>
#include <utility>

struct MatrixPair {
    std::vector<std::vector<int>> A;
    std::vector<std::vector<int>> B;
};

class MatrixGenerator {
private:
    std::mt19937 rng;

public:
    MatrixGenerator() : rng(std::random_device{}()) {}

    // Генерирует пару матриц: A (rows x cols), B (cols x rows)
    MatrixPair generateMatrices(int rows, int cols) {
        MatrixPair result;

        // Матрица A: rows x cols
        result.A = std::vector<std::vector<int>>(rows, std::vector<int>(cols));

        // Матрица B: cols x rows
        result.B = std::vector<std::vector<int>>(cols, std::vector<int>(rows));

        std::uniform_int_distribution<int> dist(0, 99);

        // Заполняем матрицу A
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                result.A[i][j] = dist(rng);
            }
        }

        // Заполняем матрицу B
        for (int i = 0; i < cols; ++i) {
            for (int j = 0; j < rows; ++j) {
                result.B[i][j] = dist(rng);
            }
        }

        return result;
    }
};