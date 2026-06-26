#pragma once
#include <vector>
#include <stack>
#include <tuple>
#include "graph.hpp"


int branching(
    std::stack<std::tuple<int, int, int>>& Stack, 
    std::vector<Edge>& Grafo, 
    const std::vector<bool>& bitstring, 
    int lower_bound, int upper_bound, int num_nodes, 
    std::vector<std::vector<AdjEdge>>& adj);