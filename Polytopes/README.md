# Polytopes: árboles generadores en código Gray

Implementación del algoritmo del paper de *polytopes* para listar **todos los árboles generadores** de un grafo de modo que dos árboles consecutivos difieran en un solo intercambio de aristas (código Gray, distancia de Hamming 2).

Cada árbol se representa como un **bitstring de largo `m`**: el bit `k` vale 1 si la arista `k` está en el árbol. El orden de las aristas en el grafo es el **encoding** y cambia la lista que se obtiene.

## Estructura

```
Polytopes/
├── main.cpp                 Programa principal: genera la lista de árboles
├── include/  src/           Biblioteca compartida
│   ├── graph               Edge, DSU con rollback, Kruskal restringido, lectura/escritura de grafos
│   ├── branching           Paso de ramificación del algoritmo (búsqueda lineal)
│   ├── branching_binario   El mismo paso con búsqueda binaria, para comparar
│   ├── algoritmo           arbolInicial() y recorrerArboles(): el ciclo completo del algoritmo
│   ├── pivote              Condición pivote y búsqueda de árboles iniciales pivote
│   └── math_utils          Conteo de árboles por Kirchhoff (lo usa el validador)
├── herramientas/
│   ├── validar.cpp          Comprueba que una lista sea correcta
│   ├── visual.cpp           Dibuja la lista como imagen
│   ├── rendimiento.cpp      Vistazo rápido de tiempos sobre una colección de grafos
│   ├── medir.cpp            Mide tiempo y memoria de una corrida (lo usa comparar.py)
│   └── comparar.py          Corre todas las mediciones y genera tablas y gráficos
├── experimentos/            Búsqueda de encodings y árboles iniciales con recorrido pivote
│   └── README.md            Qué hace cada experimento y resultados obtenidos
├── ejemplos/                Grafos de ejemplo en formato de archivo
└── docs/
    ├── rendimiento.md       Cómo medir tiempos y usar gprof, callgrind o perf
    └── historial_optimizacion.md
```

## Compilar

Requiere `g++` con C++17 (GCC 9 o superior). Todos los comandos se ejecutan **desde la carpeta `Polytopes/`**. Primero se crea la carpeta de ejecutables:

```bash
mkdir bin
```

Programa principal:

```bash
g++ -O3 -std=c++17 -Iinclude main.cpp src/graph.cpp src/branching.cpp src/algoritmo.cpp src/branching_binario.cpp -o bin/main
```

Validador:

```bash
g++ -O3 -std=c++17 -Iinclude herramientas/validar.cpp src/graph.cpp src/branching.cpp src/algoritmo.cpp src/pivote.cpp src/math_utils.cpp -o bin/validar
```

Visualizador:

```bash
g++ -O3 -std=c++17 herramientas/visual.cpp -o bin/visual
```

Medidor de rendimiento:

```bash
g++ -O3 -std=c++17 -Iinclude herramientas/rendimiento.cpp src/graph.cpp src/branching.cpp src/algoritmo.cpp src/branching_binario.cpp -o bin/rendimiento
```

Los experimentos se compilan como se indica en [`experimentos/README.md`](experimentos/README.md).

En Windows los ejecutables quedan como `bin\main.exe`, etc., y se corren con `.\bin\main`.

## Uso

### 1. Generar la lista: `main`

```bash
./bin/main completo 5 --guardar
```

**Sin `--guardar` no se escribe ningún archivo**: solo se cuentan los árboles y se mide el tiempo. Para usar después `validar` o `visual` hay que guardar la lista.

El grafo se elige con uno de estos tres modos:

| Modo | Grafo |
|---|---|
| `completo N` | Grafo completo K_N, con las aristas en orden lexicográfico (0,1), (0,2), … |
| `er N p` | Grafo aleatorio Erdős–Rényi G(N, p) |
| `archivo ruta.txt` | Grafo leído de un archivo (ver formato abajo). Así se fija un encoding propio |

Opciones:

| Opción | Efecto |
|---|---|
| `--t0 0101...` | Árbol inicial. Por defecto se usa el primer árbol lexicográfico (en K_N, la estrella del vértice 0) |
| `--max K` | Se detiene tras K árboles |
| `--guardar` | Escribe `grafo.txt` y `arboles.txt` en `Resultados/` |
| `--salida carpeta` | Los escribe en esa carpeta (no hace falta agregar `--guardar`) |
| `--branching lineal\|binario` | Cómo se busca `beta` (por defecto `lineal`). Las dos versiones dan la misma lista |

Ejemplos:

```bash
./bin/main er 50 0.3 --max 10000
```

```bash
./bin/main archivo ejemplos/k5_encoding_pivote.txt --t0 0001001011 --guardar
```

```bash
./bin/main completo 10
```

**Cuidado con el tamaño:** `arboles.txt` ocupa `m + 1` bytes por árbol. K10 tiene 10^8 árboles (≈ 4,6 GB) y un G(12, 0,5) puede pasar de 180 millones. En grafos grandes, usar `--guardar` siempre junto con `--max`.

### 2. Validar: `validar`

```bash
./bin/validar
```

Por defecto lee `Resultados/grafo.txt` y `Resultados/arboles.txt`. También acepta otras rutas: `./bin/validar grafo.txt arboles.txt`. Revisa que:

1. Cada línea sea un árbol generador del grafo.
2. No haya árboles repetidos.
3. La cantidad coincida con el teorema de Kirchhoff.
4. Cada par consecutivo difiera en exactamente 2 bits (código Gray).

Además informa cuántas transiciones son **pivote** (las dos aristas intercambiadas comparten un vértice). Termina con código 0 si la lista es válida y 1 si no.

Si se usó `--max`, la lista queda incompleta y el validador la reporta como inválida porque no coincide con Kirchhoff; las demás comprobaciones siguen sirviendo. El conteo de Kirchhoff usa `double`, así que solo es exacto mientras el número de árboles no supere ~10^15.

### 3. Visualizar: `visual`

```bash
./bin/visual
```

Acepta `[entrada] [salida] [max_filas]`. Por defecto lee `Resultados/arboles.txt`, escribe `Resultados/arboles.ppm` y dibuja como máximo 50 000 filas. Cada fila es un árbol y cada columna una arista (negro = está). El formato PPM se abre con GIMP o IrfanView, o se convierte a PNG con `magick arboles.ppm arboles.png`.

### 4. Medir el rendimiento: `rendimiento`

```bash
./bin/rendimiento
```

Corre una colección fija de grafos completos y aleatorios con las dos versiones de `branching` y compara sus tiempos. Las opciones y los comandos de profiler están en [`docs/rendimiento.md`](docs/rendimiento.md).

### 5. Tablas y gráficos comparativos: `comparar.py`

```bash
python herramientas/comparar.py
```

Compila lo necesario, mide tiempo y memoria de las dos versiones y genera las tablas y los gráficos. Está explicado en [`docs/rendimiento.md`](docs/rendimiento.md).

## Dónde quedan los resultados

Todo se escribe dentro de `Resultados/` (se crea solo y está en `.gitignore`):

| Archivo | Lo escribe | Contenido |
|---|---|---|
| `Resultados/grafo.txt` | `main --guardar` | El grafo usado, en formato de archivo (sirve para repetir la corrida con el mismo encoding) |
| `Resultados/arboles.txt` | `main --guardar` | Un bitstring por línea, en el orden del código Gray |
| `Resultados/arboles.ppm` | `visual` | La imagen |
| `Resultados/rendimiento.csv` | `rendimiento` | Tiempos por grafo |
| `Resultados/comparacion/` | `comparar.py` | Mediciones, tablas y gráficos |
| `Resultados/experimentos/*.txt` | experimentos | Ver [`experimentos/README.md`](experimentos/README.md) |

Con `--salida carpeta`, `main` escribe `carpeta/grafo.txt` y `carpeta/arboles.txt`.

## Formato de archivo de grafo

```
n m
u0 v0
u1 v1
...
```

La primera línea tiene la cantidad de vértices y de aristas. Después viene una arista por línea, con vértices de `0` a `n-1`. **La arista de la línea `k` es el bit `k`** del bitstring, así que reordenar las líneas es cambiar el encoding.

## Cómo funciona (resumen)

- El grafo es una lista de aristas `std::vector<Edge>` con `Edge {int u, v;}`.
- Los árboles son `std::vector<char>` de 0 y 1.
- La recursión del algoritmo se simula con una pila explícita de tuplas `(lower_bound, upper_bound, beta)`.
- `branching` busca el primer `beta` del intervalo cuyo bit se puede invertir manteniendo fijos los bits siguientes. Para saber si existe ese árbol llama a `hasRestrictedSpanningTree`.
- `branching_binario` encuentra el mismo `beta` con búsqueda binaria, según el Lema 24 del paper con `c = 0`. En vez de preguntar si la última diferencia puede estar *exactamente* en `j`, pregunta si puede estar en una posición *menor o igual* que `α`, lo que sí es monótono. Usa un union-find propio, con compresión de caminos y sin rollback.
- El árbol vecino se obtiene con un Kruskal de tres pesos. En vez de ordenar, recorre tres listas de índices:

  | Peso | Lista | Aristas |
  |---|---|---|
  | −2 | `wminus2` | Obligatorias |
  | −1 | `wminus1` | Las del árbol actual (para cambiar lo mínimo) |
  | 0 | `w0` | Libres |

  Las aristas que no están en ninguna lista quedan prohibidas.
- El union-find (`DSU`) usa arreglos crudos, unión por rango, **sin** compresión de caminos y con **rollback**. Así cada consulta deshace sus uniones en vez de reiniciar la estructura.

La evolución de estas decisiones y los tiempos medidos están en [`docs/historial_optimizacion.md`](docs/historial_optimizacion.md).
