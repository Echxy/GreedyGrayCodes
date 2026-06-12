
WorkFlow del codigo

 REVISA EL SI HAY ALGUN ETIQUETADO QUE ES PIVOTE

g++ -O3 -pg -std=c++17 -no-pie  main.cpp graph.cpp math_utils.cpp branching.cpp -o spanning_trees_gen
.\spanning_trees_gen
gprof spanning_tree_gen.exe gmon.out > Resultados/nombre.txt