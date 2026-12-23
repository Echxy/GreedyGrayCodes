# Historial de optimización

Notas de cómo llegó el código a su forma actual (antes estaban en `Ideas.md`). Los tiempos son los medidos en su momento, en la máquina de desarrollo.

## Evolución de las estructuras de datos

| Etapa | Cambio | Motivo |
|---|---|---|
| Inicial | `Edge {index, u, v, weight}`; los pesos se escribían en el grafo en cada iteración. Kruskal copiaba las aristas a 4 baldes (`vector<vector<Edge>>`). `DSU` con `std::vector`, compresión de caminos y `reset()` en cada llamada. Árboles en `vector<bool>`. Salida binaria. | Primera versión funcional. |
| Salida en texto | Un bitstring `0`/`1` por línea en `Resultados/`. | Fácil de leer, comparar y dibujar. |
| Kruskal por índices | Kruskal devuelve `vector<int>` de índices en vez de copias de `Edge`; sin baldes. | Menos copias. |
| Cubetas de índices | Los pesos dejan de vivir en el grafo: son tres vectores de índices `wminus2`, `wminus1`, `w0`. `Edge` queda en `{u, v}` y el grafo pasa a ser `const`. | El peso depende del árbol actual y de `beta`, no de la arista. |
| Corte por cantidad de obligatorias | `branching` no llama a `hasRestrictedSpanningTree` si hay más de `n-1` aristas obligatorias. | Evita la mayoría de las llamadas caras. |
| DSU con rollback | Arreglos crudos, sin compresión de caminos, con historial para deshacer. `find` y `unite` `inline`. | Se elimina el `reset()` O(n) de cada consulta. |
| `vector<char>` | Reemplaza a `vector<bool>`. | `vector<bool>` accede por proxy y es más lento. |
| Sin asignaciones en el ciclo | Kruskal escribe en un `mst` por referencia; los vectores se reutilizan con `clear()`. | Nada de `new` dentro del ciclo caliente. |
| `w0` como entero | En `hasRestrictedSpanningTree` las aristas libres son siempre el prefijo `0..j-2`, así que basta un tope. | Un vector menos que mantener. |

Se probó además mantener las aristas obligatorias unidas dentro del DSU mientras `branching` avanza (con `rollback(1)` al quitar una). Se revirtió por ser frágil y difícil de verificar.

## Perfilado

Compilar con perfilador:

```bash
g++ -O3 -pg -std=c++17 -no-pie -Iinclude main.cpp src/graph.cpp src/branching.cpp src/algoritmo.cpp -o bin/main
```

```bash
./bin/main completo 9 --sin-archivo
```

```bash
gprof bin/main gmon.out > ResultadosProfiler/nombre.txt
```

Observaciones:

- El cuello de botella es `hasRestrictedSpanningTree`, con entre 40 y 80% del tiempo. Le sigue el `DSU`, pero el 80% de sus llamadas vienen de esa misma función.
- No sirve búsqueda binaria en `branching`, porque la existencia de árbol no es monótona en `j`. Por eso no se puede reducir la cantidad de llamadas por ese lado.
- BFS no mejora a Kruskal: Kruskal termina siendo una pasada por las aristas más el costo del DSU, y armar listas de adyacencia ya costaría más.
- En grafos Erdős–Rényi con la misma cantidad de árboles, el tiempo crece en forma cuadrática con la cantidad de aristas y lineal con la de vértices. La conexidad del grafo tiene un costo implícito.

Perfil de K1000 con 10 000 árboles (500 mil aristas), antes de la idea del corte:

```
  %   cumulative   self  calls       self     total
96.30   440.35   440.35  1649379     0.27     0.27  hasRestrictedSpanningTree
 0.28   455.26     1.27  1664450000  0.00     0.00  DSU::unite(int, int)
 1.78   448.51     8.16  19999       0.41    22.49  branching
```

## Tiempos

| Caso | Tiempo |
|---|---|
| K10 completo (10^8 árboles), versión inicial con verificaciones en cada árbol | 8 min 50 s |
| K1000, 10 000 árboles: antes del corte | ≈ 450 s |
| K1000, 10 000 árboles: con el corte | ≈ 10 s |
| K1000, 10 000 árboles: con el corte y el Kruskal por cubetas | ≈ 8 s |
| ER n=5000, p=0,5 (6 248 242 aristas), 10 000 árboles | ≈ 90 s |
| K10 completo con la versión final (`--sin-archivo`, sin verificaciones en el ciclo; medido en otra máquina) | ≈ 45 s |
