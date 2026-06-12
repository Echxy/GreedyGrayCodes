#include "math_utils.hpp"
#include <cmath>
#include <algorithm>

// saca determinante nomas
double computeDeterminant(std::vector<std::vector<double>> matrix) {
    int n = matrix.size();
    double det = 1.0;

    for (int i = 0; i < n; ++i) {
        int pivot = i;
        for (int j = i + 1; j < n; ++j) {
            if (std::abs(matrix[j][i]) > std::abs(matrix[pivot][i])) {
                pivot = j;
            }
        }

        if (std::abs(matrix[pivot][i]) < 1e-9) return 0.0;

        if (i != pivot) {
            std::swap(matrix[i], matrix[pivot]);
            det *= -1.0; 
        }

        det *= matrix[i][i];

        for (int j = i + 1; j < n; ++j) {
            double factor = matrix[j][i] / matrix[i][i];
            for (int k = i; k < n; ++k) {
                matrix[j][k] -= factor * matrix[i][k];
            }
        }
    }
    return std::round(det); 
}

long long countSpanningTrees(int numVertices, const std::vector<Edge>& edgeList) {
    if (numVertices <= 1) return 1;

    std::vector<std::vector<double>> L(numVertices, std::vector<double>(numVertices, 0.0));

    // L = D - A
    for (const auto& edge : edgeList) {
        int u = edge.u;
        int v = edge.v;
        if (u == v) continue; 

        L[u][u] += 1.0;
        L[v][v] += 1.0;
        L[u][v] -= 1.0;
        L[v][u] -= 1.0;
    }

    // Este es el cofactor
    int subSize = numVertices - 1;
    std::vector<std::vector<double>> subMatrix(subSize, std::vector<double>(subSize, 0.0));

    for (int i = 0; i < subSize; ++i) {
        for (int j = 0; j < subSize; ++j) {
            subMatrix[i][j] = L[i][j];
        }
    }

    return static_cast<long long>(computeDeterminant(subMatrix));
}