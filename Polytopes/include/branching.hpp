#pragma once
#include <vector>
#include <stack>
#include <tuple>
#include "graph.hpp"

int branching(
    std::stack<std::tuple<int, int, int>>& Stack, 
    const std::vector<Edge>& Grafo, 
    const std::vector<bool>& bitstring, 
    int lower_bound, int upper_bound, int num_nodes, DSU& dsu,
    std::vector<int>& wminus2, std::vector<int>& w0);