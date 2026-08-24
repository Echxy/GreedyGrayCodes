#include <iostream>
#include <fstream>
#include <string>
#include <stack>
#include <tuple>
#include <vector>
#include <cstdint>
#include "graph.hpp" // Asegúrate de que esto incluye tu struct Edge y makeCompleteGraph
#include "math_utils.hpp"
#include "branching.hpp"
#include "extras.hpp"

int main(){
    int n = 6;
    generatePermutationsKn(n);    
    return 0;
}

