#pragma once
#include <vector>
#include <Eigen/Dense>

class EigenMatrixMultiplier {
public:
    // Умножает матрицы через Eigen и возвращает результат
    static std::vector<std::vector<int>> multiply(
        const std::vector<std::vector<int>>& A,
        const std::vector<std::vector<int>>& B
    ) {
        // Конвертируем std::vector в Eigen::Matrix
        Eigen::MatrixXi eigenA = toEigen(A);
        Eigen::MatrixXi eigenB = toEigen(B);

        // Умножение матриц через Eigen
        Eigen::MatrixXi eigenResult = eigenA * eigenB;

        // Конвертируем обратно в std::vector
        return fromEigen(eigenResult);
    }

private:
    // Конвертация std::vector -> Eigen::Matrix
    static Eigen::MatrixXi toEigen(const std::vector<std::vector<int>>& matrix) {
        int rows = matrix.size();
        int cols = matrix[0].size();

        Eigen::MatrixXi eigenMatrix(rows, cols);

        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                eigenMatrix(i, j) = matrix[i][j];
            }
        }

        return eigenMatrix;
    }

    // Конвертация Eigen::Matrix -> std::vector
    static std::vector<std::vector<int>> fromEigen(const Eigen::MatrixXi& eigenMatrix) {
        int rows = eigenMatrix.rows();
        int cols = eigenMatrix.cols();

        std::vector<std::vector<int>> result(rows, std::vector<int>(cols));

        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                result[i][j] = eigenMatrix(i, j);
            }
        }

        return result;
    }
};