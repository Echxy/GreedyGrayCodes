#pragma once
#include <vector>
#include <fstream>
#include <algorithm>
#include <string>
#include <iostream>
#include <sstream>
#include <stack>
#include <tuple>
#include <cstdint>
#include "graph.hpp"


void generatePermutationsKn(int n);

std::vector<Edge> parseLineToEdges(const std::string& Line);

bool check_pivot_condition(const std::vector<char>& t1, 
                           const std::vector<char>& t2, 
                           const std::vector<Edge>& Grafo);

std::string SPTgen(std::vector<Edge> G, int n);

std::string Pivot_check(std::vector<Edge> G, int n );