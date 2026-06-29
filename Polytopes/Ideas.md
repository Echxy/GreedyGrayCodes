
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

/// Comentarios del codigo
A partir de lo visto en el profiler tenemos lo siguiente:

K10 en su total arboles 10e8  se tardó 8minutos y 50 segundos sin profiler flag

visto en ER  viendo a distintos niveles de cantidad de aristas bajo misma cantidad de arboles 
tenemos que el tiempo crece cuadratico a la cantidad de aristas de un grafo, es un crecimiento lineal en vertices.

La conexidad del grafo tiene un costo implicito.

El cuello de botella durisimo es el 
hasRestrictedSpanningTree  con 40-80%   del costo
lo siguiente es el costo de DSU, pero el 80% de estos son del anterior.

La Busqueda binaria es imposible para branching pq no es monotono, por ende no se puede reducir la cantidad
de llamada de SpT

El DSU es de costo óptimo de constante de ackerman creo
BFS no es más óptimo por el tema de que el "kruskal"
termina solo haciendo una lectura de todas las aristas pal bucketsort
y luego peor de los casos es DSU veces el intervalo
siquiera armar el adj lista puede que sea más costoso

K1000 MXT 10mil arboles 500mil aristas.
  %   cumulative   self  calls       self     total 
96.30   440.35   440.35  1649379     0.27     0.27  hasRestrictedSpanningTree
0.28    455.26     1.27  1664450000  0.00     0.00  DSU::unite(int, int)
1.78    448.51     8.16  19999       0.41    22.49  branching

// idea 27 strat
el cuello de botella es spanning tree, y podría en branching como 
solo trabaja con pesos -2 y 0 que quiero ver podría meter los indices
en dos vectores y gg   sería  ackerman*m, los cargo en memoria y corto
la cantidad de hasRestrictedSpanning trees  si pongo un  if  w-2 <= n-1  en branching

Ahora ese mismo K1000 MXT 10mil arboles 500mil aristas es de tiempo 10 segundos, aplicando esta idea adicionalmente a kruskal todo baja a 8.

Con todos los cambios anteriores se termina con el ejemplo de que 
Erdos renyi de n5000 p=0.5  6248242 aristas y 10mil arboles se tarda 90segundos 

