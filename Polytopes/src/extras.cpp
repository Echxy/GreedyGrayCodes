#include "extras.hpp"
#include "branching.hpp"
#include <vector>
#include <fstream>
#include <iostream>
#include <string>
#include <algorithm>
#include <sstream>
#include <stack>
#include <tuple>
#include <cstdint>


// Función que genera un archivo de texto con 
// permutaciones de enconding de un Completo K_n
void generatePermutationsKn(int n){
    // creo nombre de archivo
    std::string nombre_archivo = "Resultados/PermutacionesK" +std::to_string(n) + ".txt";

    // reviso 
    std::ofstream outfile(nombre_archivo);
    if (!outfile.is_open()) {
        std::cerr << "Error al abrir el archivo: " << nombre_archivo << std::endl;
    }
    
   // vector inicial 
   std::vector<Edge> L0 = makeCompleteGraph(n);

   auto compareEdges = [](const Edge& a, const Edge& b){
    if (a.u != b.u) return a.u < b.u;
    return a.v < b.v;
   };

   std::sort(L0.begin(), L0.end(), compareEdges);

   do {
      for (size_t i = 0; i < L0.size(); ++i) {
        outfile << L0[i].u << " " << L0[i].v << (i + 1 == L0.size() ? "" : " "); 
      }
      outfile << "\n"; //
   } while (std::next_permutation( L0.begin(),  L0.end(), compareEdges));

   outfile.close();
   
   // mensaje quiero checkear la cantidad de lineas en outfile
   std::cout << "Archivo generado: " << nombre_archivo <<std::endl;

}


// Función que convierte una linea de texto en un vector de aristas
std::vector<Edge> parseLineToEdges( std::string& Line){

    std::vector<Edge> edges;
    std::istringstream iss(Line);
    int u,v;

    while (iss >> u >> v) {
        edges.push_back({u,v});
    }
    return edges;
}


// Funcion que verifica la condicion de pivote entre dos bool
bool check_pivot_condition(const std::vector<char>& t1, 
                           const std::vector<char>& t2, 
                           const std::vector<Edge>& Grafo) {
    
    int diferencias = 0;
    int arista_saliente = -1;
    int arista_entrante = -1;

    // 1. Búsqueda simultánea de diferencias
    for (size_t i = 0; i < t1.size(); ++i) {
        if (t1[i] != t2[i]) {
            diferencias++;
            
            // (Early Exit): 
            if (diferencias > 2) {
                return false; 
            }

            // Identificamos quién entra y quién sale
            if (t1[i]) {
                arista_saliente = i; // Estaba en T1, pero se apagó en T2
            } else {
                arista_entrante = i; // No estaba en T1, pero se encendió en T2
            }
        }
    }
    if (diferencias != 2 || arista_entrante == -1 || arista_saliente == -1) {     
        std::cout << "tonto\n";
        return false;
    }
    // 3. Verificación de la propiedad estructural (Compartir Vértice)
    const Edge& e_out = Grafo[arista_saliente];
    const Edge& e_in  = Grafo[arista_entrante];

    bool comparten_nodo = (e_out.u == e_in.u) || (e_out.u == e_in.v) ||
                          (e_out.v == e_in.u) || (e_out.v == e_in.v);

    // if (!comparten_nodo) {
    //     std::cout << "e1 es: " << e_in.u << " y " << e_in.v << " ";
    //     std::cout << "e2 es: " << e_out.u << " y " << e_out.v << " ";
    // }

    return comparten_nodo;
}

std::string SPTgen(std::vector<Edge> G, int n) {

    DSU global_dsu(n);
    std::vector<int> wminus2_global;
    std::vector<int> w0_global;
    std::vector<int> wminus1_global;
    std::vector<int> ww;
    std::vector<int> mst;
    mst.reserve(n-1);

    std::ostringstream SPTs; // aqui meto los árboles


    int total_edges = G.size();
    std::vector<char> bitstring_global;
    std::vector<char> bit2;
    bitstring_global.reserve(total_edges);


    for (int i = 0; i < total_edges; i++) w0_global.push_back(i);
    bucketKruskalRestricted(n, G, mst, global_dsu, wminus2_global, wminus1_global, w0_global);
    getIndicatorVector(total_edges, mst, bitstring_global);

    w0_global.clear();

    for (bool bit: bitstring_global) { SPTs << (bit? '1' : '0'); }
    SPTs << '\n';

    // Valores iniciales
    int lower_bound = 1;
    int upper_bound = total_edges;
    std::stack<std::tuple<int, int, int>> stack;

    bit2 = bitstring_global;
    branching(stack, G, bitstring_global, lower_bound, upper_bound, n, global_dsu, ww);


    while (!stack.empty()) {
        auto [lb, ub, beta] = stack.top();
        stack.pop();
        
         wminus1_global.clear();
         wminus2_global.clear();
         w0_global.clear();


        for (int k = 0; k < beta-1; k++){
            if(bitstring_global[k]){
                wminus1_global.push_back(k);
            } else{
                w0_global.push_back(k);
            }
        }

        if(!bitstring_global[beta-1]) wminus2_global.push_back(beta-1);

        // si el bitstring en k=1 peso -2, k=0 peso 1
        for (size_t k = beta; k < total_edges; k++){
            if (bitstring_global[k]) wminus2_global.push_back(k);
        }

        bucketKruskalRestricted(n, G, mst,global_dsu, wminus2_global, wminus1_global, w0_global);
        getIndicatorVector(total_edges, mst, bitstring_global);

        // // // check de gray code
        if (!GreyCodeCheck(bit2, bitstring_global)){
            std::cout << "no es gc gg \n";
            for (bool b : bit2){ std::cout << b;} std::cout << "\n vs \n";
            for (bool b : bitstring_global) { std::cout << b;} std::cout << "\n";
            break; 
        }

        bit2 = bitstring_global;
       
        
        for (bool bit: bitstring_global) { SPTs << (bit? '1' : '0'); }
        SPTs << '\n';

        if (!isSpanningTree(n, G, bitstring_global, global_dsu)) {std::cout << "No es arbol\n"; break;}


        branching(stack, G, bitstring_global, beta + 1, ub, n, global_dsu,ww);
        branching(stack, G, bitstring_global, 1, beta - 1, n, global_dsu,ww);
    }

    return SPTs.str();
}


std::string Pivot_check(std::vector<Edge> G, int n ) {

    
    int total_edges = G.size();
    DSU global_dsu(n);

    // Ahora recibo el archivo que hizo el STPgen
    std::string SPTList = SPTgen(G,n);
    std::istringstream input(SPTList);

    std::ostringstream Ts; // aqui meto los árboles

    std::vector<std::string> secuencias;
    std::string linea;

    while (getline(input, linea)) {
        if (!linea.empty() && linea.back() == '\r') linea.pop_back();
        if (!linea.empty()) secuencias.push_back(linea);
    }

    // itero sobre cada config de árbol
    for (size_t i = 0; i < secuencias.size(); i++){

        bool pivote_exito = true;

        std::vector<int> wminus2_global;
        std::vector<int> w0_global;
        std::vector<int> wminus1_global;
        std::vector<int> ww;
        std::vector<int> mst;
        mst.reserve(n-1);
        std::vector<char> bitstring_global;
        std::vector<char> bit2;
        bitstring_global.reserve(total_edges);

        // codeo el T0 en bitstring global
        for (char c : secuencias[i]){ bitstring_global.push_back(c - '0'); }
        
     
        int lower_bound = 1;
        int upper_bound = total_edges;
        std::stack<std::tuple<int, int, int>> stack;

        // El primero
        branching(stack, G, bitstring_global, lower_bound, upper_bound, n, global_dsu,ww);
        bit2 = bitstring_global;

        while (!stack.empty() && pivote_exito) {
            auto [lb, ub, beta] = stack.top();
            stack.pop();

            bit2 = bitstring_global;
            
            wminus1_global.clear();
            wminus2_global.clear();
            w0_global.clear();

            for (int k = 0; k < beta-1; k++){
                if(bitstring_global[k]){
                    wminus1_global.push_back(k);
                } else{
                    w0_global.push_back(k);
                }
            }
            if(!bitstring_global[beta-1]) wminus2_global.push_back(beta-1);

            for( size_t k = beta; k < total_edges; k++){
                if (bitstring_global[k]) wminus2_global.push_back(k);
            }

            bucketKruskalRestricted(n, G, mst, global_dsu, wminus2_global, wminus1_global, w0_global);
            getIndicatorVector(total_edges, mst, bitstring_global);

            if (bitstring_global == bit2) std::cout << "imbecil\n";
            bool pivotcheck = check_pivot_condition(bitstring_global, bit2, G);
            
            if(!pivotcheck){
                // dio malo
                // std::cout << "stringA: "; 
                // for (char c: bitstring_global){
                //     std::cout << static_cast<int>(c);
                // };
                
                // std::cout << " StringB: ";
                // for (char c: bit2){
                //     std::cout << static_cast<int>(c);
                // };
                // std::cout << "\n"; 
                pivote_exito = false;
            } 

            branching(stack, G, bitstring_global, beta + 1, ub, n, global_dsu,ww);
            branching(stack, G, bitstring_global, 1, beta - 1, n, global_dsu,ww);

        }

        if (pivote_exito) {
            // Exito menciona string inicial ganadora
            Ts << secuencias[i] << '\n';
            std::cout << secuencias[i] << " es ganador\n" ;

        }
        else{
           // cout << secuencias[i] << " perdedorrrrrrrrrrrrrrrrrrrrrrrrrrrr\n";
        }

    }

    return Ts.str();
}