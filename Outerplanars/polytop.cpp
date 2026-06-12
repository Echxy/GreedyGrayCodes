#include <iostream>
#include <vector>
#include <string>
#include <stack>
#include <bitset>
#include <numeric> // Para std::iota
#include <fstream> // archivo
#include <random> // para el Erdos
#include <cmath> // para el kirkchoff

using namespace std;

// tengo que usar longlong



/// Aqui quiero TODAS LAS ESTRUCTURAS DE DATOS PREVIAS 

// Representación de la arista con índice y peso
struct Edge {
    int index;
    int u;
    int v;
    int weight;
};


// 2. Reutilizamos DSU para detectar ciclos
struct DSU {
    std::vector<int> parent;
    std::vector<int> rank;

    DSU(int n) {
        parent.resize(n);
        rank.assign(n, 0);
        std::iota(parent.begin(), parent.end(), 0);
    }

    int find(int i) {
        if (parent[i] == i) return i;
        return parent[i] = find(parent[i]);
    }

    bool unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);

        if (root_i != root_j) {
            if (rank[root_i] < rank[root_j]) {
                parent[root_i] = root_j;
            } else if (rank[root_i] > rank[root_j]) {
                parent[root_j] = root_i;
            } else {
                parent[root_j] = root_i;
                rank[root_i]++;
            }
            return true; // No había ciclo
        }
        return false; // ¡Detecta ciclo!
    }
};
/////////////////////////////
// Function to compute the determinant of an (n-1)x(n-1) matrix using Gaussian Elimination
double computeDeterminant(std::vector<std::vector<double>> matrix) {
    int n = matrix.size();
    double det = 1.0;

    for (int i = 0; i < n; ++i) {
        // Pivot selection: Find the maximum element in the current column
        int pivot = i;
        for (int j = i + 1; j < n; ++j) {
            if (std::abs(matrix[j][i]) > std::abs(matrix[pivot][i])) {
                pivot = j;
            }
        }

        // If the pivot element is 0 (or extremely close), the determinant is 0
        if (std::abs(matrix[pivot][i]) < 1e-9) {
            return 0.0;
        }

        // Swap the current row with the pivot row if necessary
        if (i != pivot) {
            std::swap(matrix[i], matrix[pivot]);
            det *= -1.0; // Swapping rows changes the sign of the determinant
        }

        det *= matrix[i][i];

        // Eliminate the entries below the current diagonal element
        for (int j = i + 1; j < n; ++j) {
            double factor = matrix[j][i] / matrix[i][i];
            for (int k = i; k < n; ++k) {
                matrix[j][k] -= factor * matrix[i][k];
            }
        }
    }

    return std::round(det); // Rounding handles potential floating-point imprecision
}



////////////////////////////////////////////////////////////////

// Aqui las funciones auxiliares

// Usamos un template para definir el tamaño del bitset en tiempo de compilación
template <size_t MAX_EDGES>
std::bitset<MAX_EDGES> getIndicatorBitset(std::vector<Edge> &subset) {
    // std::bitset se inicializa automáticamente con todos los bits en 0
    std::bitset<MAX_EDGES> indicator;

    for (const auto& edge : subset) {
        // Corregido: estricto menor (<) para no salirnos de la memoria
        if (edge.index >= 0 && edge.index < MAX_EDGES) {
            indicator[edge.index] = 1; // Seteamos el bit a 1 (true)
        } else {
            std::cerr << "Advertencia: Índice de arista (" << edge.index << ") fuera de rango." << std::endl;
        }
    }

    return indicator;
}

/// Función de check para spanning tree
template <size_t MAX_EDGES>
bool isSpanningTree(int num_nodes, const std::vector<Edge>& fullEdgeList, const std::bitset<MAX_EDGES>& indicator) {
        
    // Paso 1: Contar aristas activas en el binario
    if (indicator.count() != static_cast<size_t>(num_nodes - 1)) {
        return false;
    }

    // Paso 2: Verificar aciclicidad usando DSU
    DSU dsu(num_nodes);
    
    // Iteramos sobre el bitset usando .size()
    for (size_t i = 0; i < indicator.size(); ++i) {
        // .test(i) revisa si el bit en el índice i es 1 (true)
        if (indicator.test(i)) {
            // Extraemos la arista directamente por índice O(1)
            const Edge& current_edge = fullEdgeList[i];
            
            // Si unite retorna false, los nodos ya estaban conectados, ergo hay un ciclo.
            if (!dsu.unite(current_edge.u, current_edge.v)) {
                return false; 
            }
        }
    }   

    return true;
}

// Función de Kruskal usando Bucket Sort
// Función Kruskal restringida que retorna un vector vacío si toca una arista positiva

// CASO BORDE RARO
// SI HAY MUCHAS ARISTAS DE PESO NEGATIVO Y KRUSKAL TERMINA CON SOLO NEGATIVAS ES UN ERROR 
// ESTO solo puede pasar si: el grafo es el mismo o si se impuso más de las aristas necesarias.
std::vector<Edge> bucketKruskalRestricted(int num_nodes, const std::vector<Edge> &edgeList) {
    // Buckets para pesos -2, -1, 0, 1 (índices 0, 1, 2, 3 respectivamente)
    std::vector<std::vector<Edge>> buckets(4);
    
    for (const auto& edge : edgeList) {
        if (edge.weight >= -2 && edge.weight <= 1) {
            buckets[edge.weight + 2].push_back(edge);
        }
    }

    if (buckets[0].size() > (num_nodes-1)) {
        // cout << "Troleo borde" << endl;
        return {}; // Retorna un vector vacío inmediatamente
    }

    DSU dsu(num_nodes);
    std::vector<Edge> mst;

    // Recorremos los pesos: -2, -1, 0, 1

    for (const auto& edge : buckets[0]) {
        if (dsu.unite(edge.u, edge.v)) {
            mst.push_back(edge);
        }
        else {
            return {}; // Si detectamos un ciclo con aristas de peso -2, es un error
        }
    }

    for (int current_weight = -1; current_weight <= 1; ++current_weight) {
        int bucket_index = current_weight + 2; // Ajustamos el índice para acceder al bucket correcto
        
        for (const auto& edge : buckets[bucket_index]) {
            // Intentamos unir los componentes
            if (dsu.unite(edge.u, edge.v)) {
                
                // Si la arista necesaria tiene peso positivo, cortamos todo
                if (current_weight > 0) {
                    // cout << "Troleo" << endl;
                    return {}; // Retorna un vector vacío inmediatamente
                }
                
                mst.push_back(edge);
            }
        }
    }

    return mst;
}

// Function to calculate the number of spanning trees using Kirchhoff's Theorem
long long countSpanningTrees(int numVertices, const std::vector<Edge>& edgeList) {
    if (numVertices <= 1) return 1;

    // 1. Initialize the Laplacian Matrix L with zeros
    std::vector<std::vector<double>> L(numVertices, std::vector<double>(numVertices, 0.0));

    // 2. Populate the Laplacian Matrix from the edgelist
    for (const auto& edge : edgeList) {
        int u = edge.u;
        int v = edge.v;

        // Skip self-loops if present, as they don't affect spanning trees
        if (u == v) continue; 

        // Update Degree Matrix elements (Diagonal)
        L[u][u] += 1.0;
        L[v][v] += 1.0;

        // Update Adjacency Matrix elements (Off-diagonal)
        L[u][v] -= 1.0;
        L[v][u] -= 1.0;
    }

    // 3. Create the cofactor submatrix L* by removing the last row and column
    int subSize = numVertices - 1;
    std::vector<std::vector<double>> subMatrix(subSize, std::vector<double>(subSize, 0.0));

    for (int i = 0; i < subSize; ++i) {
        for (int j = 0; j < subSize; ++j) {
            subMatrix[i][j] = L[i][j];
        }
    }

    // 4. Calculate the determinant of the submatrix
    double result = computeDeterminant(subMatrix);

    return static_cast<long long>(result);
}


///////////////////////////////////////////////////
/// Ahora el código principal 

// Ojo que asumo de que lower_bound parte del 1
// y upper_bound parte del total de aristas, ambos inclusive
template <size_t MAX_EDGES>
int branching(
    std::stack< std::tuple<int,int,int>> &Stack, 
    std::vector<Edge>&Grafo, std::bitset<MAX_EDGES> bitstring, 
    int lower_bound, int upper_bound, int num_nodes) {

    if (lower_bound > upper_bound) {
        return 0; // fracaso, intervalo inválido
    }
    
    // Entonces lo que yo quiero es ahora buscar el hamming distance
    for (int j = lower_bound; j <= upper_bound; j++) {
        


        // Quiero todos los pesos de Grafo en 0
        for (auto& edge : Grafo) {
            edge.weight = 0;
        }
        // Ahora voy a recorrer de fin a principio con el bistring segun j asignando pesos al grafo
        // Este es el al revez
        // si el bit es 0, entonces cambia a 1 entonces peso es -2
        // si el bit es 1, entonces cambia a 0 entonces peso es +1


        // estamos indexados del 0 entonces j-1  sería el lugar del bitstring que quiero cambiar
        Grafo[j-1].weight = bitstring.test(j-1) ? 1 : -2;
        
        // de ahí en adelante
        for (int i = j; i < Grafo.size(); i++) {
            Grafo[i].weight = bitstring.test(i) ? -2 : 1;
        }

        // Kruskal 
        std::vector<Edge> mst = bucketKruskalRestricted(num_nodes, Grafo);
        
        // si es vacía entonces este hamming distance es imposible 
        // y tendria que iterar al siguiente j
        // de lo contrario este es la solución del minimo y tengo que entregar
        if (!mst.empty()) {

           
            // j es mi hamming distance

            Stack.push({lower_bound, upper_bound,j});
            return 1; // exito
        }

    }
    // Si llegamos acá no existe el hamming y que de nada
    return 0; // fracaso
}   


std::vector<Edge> makeCompleteGraph(int n) {
    std::vector<Edge> edges;
    int id = 0;
    
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            edges.push_back({id++, i, j, 0});
        }
    }
    
    return edges;
}

std::vector<Edge> genErdosRenyi(int num_nodes, double proba) {
    std::vector<Edge> edgelist;
    int edgeId = 0;

    // set up
    std::random_device rd;
    std::mt19937 gen(rd());

    // Distribution
    std::uniform_real_distribution<double> probDist(0.0,1.0);

    for (int u = 0; u < num_nodes; u++){

        for( int v = u+1; v < num_nodes; v++){
            if ( u == v) continue;

            if (probDist(gen) <= proba) {
                
                Edge newEdge = {edgeId,u,v,0};
                edgeId++;
                edgelist.push_back(newEdge);
            }
        }
    }
    return edgelist;
}



int main() {

    int num_nodes = 4;
    int total_edges = 0;

    for (int i = 0; i < num_nodes; i++){
        total_edges += i;
    }
    constexpr size_t MAX_EDGES = 6; // Para bitset
    std::cout << "aristas " << total_edges << std::endl;

    if (MAX_EDGES != total_edges){
        std::cout << " error en la cantidad de aristas " << std::endl;
        return 0;
    }

    std::vector<Edge> Grafo = makeCompleteGraph(num_nodes);

    long long spanningTreeCount = countSpanningTrees(num_nodes, Grafo);

    for (const auto& edge : Grafo) {
        cout << "Edge index: " << edge.index << ", u: " << edge.u << ", v: " << edge.v << ", weight: " << edge.weight << endl;
    }

    std::ofstream archivo("bitset.txt");

    if (!archivo.is_open()) {
        std::cerr << "Error al abrir el archivo para escribir." << std::endl;
        return 1;
    }

    
    std::vector<Edge> T0 = bucketKruskalRestricted(num_nodes,Grafo);

    for (const auto& edge : T0) {
        cout << "Edge index: " << edge.index << ", u: " << edge.u << ", v: " << edge.v << ", weight: " << edge.weight << endl;
    }


    // Subgrafo de prueba simulando que solo tenemos las aristas 0, 2 y 3
    // std::vector<Edge> T0 = {
    //     {0, 0, 1, 0}, // Arista índice 0
    //     {1, 1, 2, 0}, // Arista índice 1
    //     {3, 3, 0, 0}, // Arista índice 2
    //     {9,4,3,0} // Arista índice 3
    // };

    std::bitset<MAX_EDGES> binario = getIndicatorBitset<MAX_EDGES>(T0);

    
   

    // revisar si es arbol
    if (isSpanningTree(num_nodes, Grafo, binario)) {
       std::cout << "T0 es un árbol recubridor." << std::endl;
    } else {
        std::cout << "T0 NO es un árbol recubridor." << std::endl;
    }
    // Salida esperada: El binario es: 10110


    //// Tengo el grafo principal Grafo y el árbol T0 y su bitstring 
    int lower_bound = 1;
    int upper_bound = total_edges;


    // inicializar la pila o stack
    std::stack< std::tuple<int,int,int> > stack;

    // para contar arboles
    long long  conteo_arboles = 1;

    // iteracion 0 , este es G1 
    branching(stack, 
        Grafo, binario, 
        lower_bound, upper_bound, num_nodes);

    std::bitset<MAX_EDGES> bitstring = binario;

    // Mientras tenga del stack
    while (!stack.empty()) {
        // saco el intervalo de la pila

        auto [lb, ub,beta] = stack.top();
        stack.pop();

    /// En caso existoso, hago un segundo kruskal para minimizar hamming distance,
        for ( int k = 0 ; k < beta-1; k++) {
            // si el bitstring en k es 0 entonces  peso 0
            // si el bitstring en k es 1 entonces  peso -1
            Grafo[k].weight = bitstring.test(k) ? -1 : 0;
        }

        Grafo[beta-1].weight = bitstring.test(beta-1) ? 1 : -2;

        for ( int k = beta ; k < Grafo.size(); k++) {
            // si el bitstring en k es 0 entonces  peso -1
            // si el bitstring en k es 1 entonces  peso -2
            Grafo[k].weight = bitstring.test(k) ? -2 : 1;
        }

        // Segundo kruskal
        // cout << "----------------------------------------" << endl;
        // cout << "Grafo con pesos asignados para beta = " << beta << ":" << endl;
        // for (const auto& edge : Grafo) {
        //     cout << "Edge index: " << edge.index << ", u: " << edge.u << ", v: " << edge.v << ", weight: " << edge.weight << endl;
        // }
        // cout << "----------------------------------------" << endl;

        std::vector<Edge> mst = bucketKruskalRestricted(num_nodes, Grafo);

        // paso el mst a bitstring 
        bitstring = getIndicatorBitset<MAX_EDGES>(mst);

        // archivo para escribir
        archivo << bitstring << std::endl;

        // cout << "----------------------------------------" << endl;
        // cout << "Pop" << " Beta: " << beta  << " bitset "<< bitstring << endl;
        if ( isSpanningTree(num_nodes, Grafo, bitstring) ) {
            conteo_arboles++;
        } else {
            cout << "No es arbol" << endl;
            break;
        }

        // hago los branching con ese intervalo  I / beta
        // si ub es igual a beta entonces es nulo y no lo hago
   
        int t1 = branching( stack, Grafo, bitstring, beta + 1, ub, num_nodes);
        // cout << "I1: [" << beta << ", " << ub << "]" << endl;

        int t2 = branching( stack, Grafo, bitstring, 1, beta - 1, num_nodes);
        // cout << "I2: [1, " << beta-1 << "]" << endl;
        
        //cout << "stack size: " << stack.size() << endl;

    }

    archivo.close();
    
    std::cout << "Total de árboles recubridores encontrados: " << conteo_arboles << std::endl;
    std::cout << "Total de árboles segun kirkchoff: " << spanningTreeCount << std::endl;
    return 0;
}