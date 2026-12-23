# Experimentos: ¿existe un recorrido Gray *pivote*?

## La pregunta

Sea `ALG_G(T, π)` el algoritmo de `main` aplicado al grafo `G` con árbol inicial `T` y encoding `π` (el orden de las aristas). La lista que devuelve siempre es código Gray. Se busca saber si existe algún par `(T, π)` para el que además **cada transición sea pivote**: la arista que sale y la que entra comparten un vértice.

Se estudia la familia de grafos completos K_n, porque se sabe que se pueden listar con pivote usando otro algoritmo.

## Programas

Se compilan **desde la carpeta `Polytopes/`**, después de crear `bin/` (ver el README principal):

```bash
g++ -O3 -std=c++17 -Iinclude experimentos/arboles_iniciales.cpp src/graph.cpp src/branching.cpp src/algoritmo.cpp src/pivote.cpp -o bin/arboles_iniciales
```

```bash
g++ -O3 -std=c++17 -Iinclude experimentos/encodings_exhaustivo.cpp src/graph.cpp src/branching.cpp src/algoritmo.cpp src/pivote.cpp -o bin/encodings_exhaustivo
```

```bash
g++ -O3 -std=c++17 -Iinclude experimentos/encodings_aleatorio.cpp src/graph.cpp src/branching.cpp src/algoritmo.cpp src/pivote.cpp -o bin/encodings_aleatorio
```

| Programa | Qué prueba | Costo | Salida |
|---|---|---|---|
| `arboles_iniciales` | Encoding **fijo**: prueba todos los árboles iniciales `T` | \|T(G)\| recorridos | `Resultados/experimentos/arboles_iniciales.txt` |
| `encodings_exhaustivo` | **Todos** los encodings, y para cada uno todos los `T` | m! · \|T(G)\| recorridos | `Resultados/experimentos/encodings_exhaustivo_n<N>_m<M>.txt` |
| `encodings_aleatorio` | Encodings **al azar** de K_N, con las primeras aristas fijas | muestras · \|T(G)\| recorridos | `Resultados/experimentos/encodings_aleatorio_K<N>.txt` |

Los tres cortan cada recorrido en la primera transición que no es pivote, así que un `T` perdedor cuesta mucho menos que un recorrido completo.

### `arboles_iniciales`

```bash
./bin/arboles_iniciales completo 4
```

Acepta `completo N`, `er N p` o `archivo ruta`, y opcionalmente una ruta de salida al final. El archivo lista el encoding y los árboles iniciales ganadores, uno por línea.

### `encodings_exhaustivo`

```bash
./bin/encodings_exhaustivo completo 5
```

```bash
./bin/encodings_exhaustivo archivo ejemplos/k4_dos_hojas.txt 100000
```

El número final opcional limita la cantidad de permutaciones. Las permutaciones se recorren en orden lexicográfico (`std::next_permutation`). En el archivo de salida, cada éxito aparece así:

```
Exito en Encoding: {0, 1} {0, 2} ...
Con arboles:
<bitstring de cada T ganador>
```

Al final imprime cuántas permutaciones probó, cuántos encodings tienen algún `T` pivote, cuántos pares `(encoding, T)` hay y cuántos bitstrings ganadores distintos aparecieron.

### `encodings_aleatorio`

```bash
./bin/encodings_aleatorio 6 1000000
```

Acepta `N muestras [fijas] [semilla]`. Ordena las aristas de K_N dejando primero la estrella del vértice `N-1`, mantiene fijas las primeras `fijas` aristas (por defecto `N-1`, es decir, esa estrella) y baraja el resto en cada muestra. La semilla queda escrita en el archivo para poder repetir la corrida. Puede probar encodings repetidos.

### Revisar un caso concreto

Para ver la lista completa de un par `(encoding, T)` encontrado, se escribe el encoding como archivo de grafo y se corre `main` con `--t0`:

```bash
./bin/main archivo ejemplos/k5_encoding_pivote.txt --t0 0001001011 --salida Resultados/caso
```

```bash
./bin/validar Resultados/caso/grafo.txt Resultados/caso/arboles.txt
```

El validador debe informar `124 de 124 (es Gray PIVOTE)`.

## Resultados

### K4 (m = 6)

- 6! = 720 encodings y 16 árboles: 11 520 pares `(encoding, T)`.
- **504 encodings (70%)** tienen algún `T` con recorrido pivote, y hay **3288 pares** ganadores.
- Todos los encodings que empiezan con las aristas del vértice 0, `{(0,1), (0,2), (0,3), …}`, están entre los ganadores.
- Con el encoding natural, 2 de los 16 árboles iniciales funcionan.

### K5 (m = 10)

- 10! = 3 628 800 encodings y 125 árboles: 4,5 × 10^8 pares.
- **1560 encodings (0,043%)** tienen algún `T` pivote, con **2640 pares** ganadores.
- Con el encoding natural, **ninguno** de los 125 árboles iniciales funciona. Por eso el primer experimento (que solo variaba `T`) concluyó que K5 no tenía solución; variar el encoding sí la encuentra.
- Ejemplo: `ejemplos/k5_encoding_pivote.txt` con `T = 0001001011`.
- La búsqueda completa tarda unos 18 minutos.

### K4 con dos hojas (`ejemplos/k4_dos_hojas.txt`, n = 6, m = 8)

- 8! = 40 320 encodings: **28 224 (70%)** tienen algún `T` pivote, con 184 128 pares.
- Es la misma proporción que K4. Tiene sentido: las aristas colgantes están en todos los árboles y nunca se intercambian.

### K6 (m = 15)

15! ≈ 1,3 × 10^12 encodings por 1296 árboles: inviable por fuerza bruta. Se probó un millón de permutaciones durante más de 5 horas sin encontrar casos. Queda buscar un patrón en los resultados de K4 y K5.

## Sobre "árboles iniciales distintos"

`encodings_exhaustivo` también cuenta cuántos **bitstrings** ganadores distintos aparecen: 20 en K4 y 21 en K5. Hay que leer ese número con cuidado. El mismo bitstring representa árboles distintos según el encoding, porque el bit `k` es otra arista. Por eso en K4 aparecen 20 bitstrings aunque K4 solo tenga 16 árboles: son los C(6,3) = 20 patrones posibles de 3 unos. Un patrón que en un encoding es un triángulo puede ser un árbol en otro. La comparación justa para K5 es contra los C(10,4) = 210 patrones posibles, no contra sus 125 árboles.
