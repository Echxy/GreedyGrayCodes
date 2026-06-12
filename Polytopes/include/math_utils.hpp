#pragma once
#include <vector>
#include "graph.hpp"

double computeDeterminant(std::vector<std::vector<double>> matrix);
long long countSpanningTrees(int numVertices, const std::vector<Edge>& edgeList);