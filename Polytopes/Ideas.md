
WorkFlow del codigo

 REVISA EL SI HAY ALGUN ETIQUETADO QUE ES PIVOTE

// Compilar main con profiler
g++ -O3 -pg -std=c++17 -no-pie -Iinclude main.cpp src/graph.cpp src/math_utils.cpp src/branching.cpp -o STG
.\STG
gprof STG.exe gmon.out > ResultadosProfiler/nombre.txt

// Compilar solo main
g++ -O3 -std=c++17 -Iinclude main.cpp src/graph.cpp src/math_utils.cpp src/branching.cpp -o STG
.\STG


// Compilar visualizador
g++ -O3 -std=c++17  visual.cpp -o visual
.\visual


---- To do list ------

Implementar BFS en vez de union find 
Graph Traversal

Ver busqueda binaria en el branching

revisar no duplicadors en el graycode
