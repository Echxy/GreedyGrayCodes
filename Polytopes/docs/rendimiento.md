# Medir el rendimiento

Todos los comandos se ejecutan **desde la carpeta `Polytopes/`**. Crear antes las carpetas de salida (ambas están en `.gitignore`); si alguna ya existe, se omite:

```bash
mkdir bin
```

```bash
mkdir ResultadosProfiler
```

Hay dos preguntas distintas y conviene no mezclarlas:

- **¿Cuánto tarda?** → `rendimiento`, compilado sin profiler.
- **¿En qué función se va el tiempo?** → gprof, callgrind o perf. El profiler agrega sobrecosto, así que sus tiempos absolutos no sirven para comparar versiones.

## 1. Tiempos: `rendimiento`

```bash
g++ -O3 -std=c++17 -Iinclude herramientas/rendimiento.cpp src/graph.cpp src/branching.cpp src/algoritmo.cpp -o bin/rendimiento
```

```bash
./bin/rendimiento
```

Tarda cerca de 40 segundos. Muestra una tabla y la guarda en `Resultados/rendimiento.csv`. Corre cuatro grupos:

| Grupo | Grafos | Árboles |
|---|---|---|
| `completo` (pequeños) | K6 a K9 | Todos |
| `completo` (grandes) | K50, K100, K200, K400 | Hasta 10 000 |
| `er_densidad` | n = 200 con p = 0,1 / 0,3 / 0,5 / 0,9 | Hasta 10 000 |
| `er_tamano` | p = 0,5 con n = 100 / 400 / 800 | Hasta 10 000 |

Los grafos aleatorios usan una semilla fija, así que son los mismos en cada corrida con el mismo compilador. Cada caso se repite 3 veces y se reporta la mediana. La columna `us/arbol` (microsegundos por árbol) es la que permite comparar grafos distintos. No se mide la creación del grafo ni la escritura a disco.

| Opción | Efecto |
|---|---|
| `--rep R` | Repeticiones por caso (por defecto 3) |
| `--max K` | Tope de árboles en los grafos grandes (por defecto 10000) |
| `--salida ruta.csv` | Otro archivo, por ejemplo para comparar antes y después de un cambio |

Una pasada rápida:

```bash
./bin/rendimiento --rep 1 --max 1000
```

Para cambiar los grafos se edita la lista `casos` al principio de `main` en `herramientas/rendimiento.cpp`.

## 2. gprof

Funciona en Linux y en Windows con MinGW. Se compila con `-pg`:

```bash
g++ -O3 -pg -no-pie -std=c++17 -Iinclude main.cpp src/graph.cpp src/branching.cpp src/algoritmo.cpp -o bin/main_gprof
```

Al correrlo se crea `gmon.out` en la carpeta actual (se sobrescribe en cada corrida):

```bash
./bin/main_gprof completo 200 --max 10000 --sin-archivo
```

```bash
gprof -b -p bin/main_gprof gmon.out > ResultadosProfiler/k200.txt
```

En Windows el ejecutable es `bin/main_gprof.exe`. `-b` quita las explicaciones y `-p` deja solo la tabla por función; con `-q` en lugar de `-p` se ve quién llama a quién.

- Usar una corrida de al menos un segundo: gprof toma una muestra cada 0,01 s.
- Con `-O3`, `DSU::find`, `unite` y `rollback` quedan *inline*: su tiempo aparece sumado a la función que las llama. No conviene forzar `-fno-inline`, porque cambia mucho el programa que se mide. Para separarlas, usar callgrind.

## 3. callgrind (valgrind)

Solo Linux o WSL. Cuenta instrucciones en vez de tomar muestras, por lo que casi no varía entre corridas y sirve para comparar cambios pequeños. Es mucho más lento, así que conviene un caso chico.

```bash
g++ -O3 -g -std=c++17 -Iinclude main.cpp src/graph.cpp src/branching.cpp src/algoritmo.cpp -o bin/main_debug
```

```bash
valgrind --tool=callgrind --callgrind-out-file=ResultadosProfiler/callgrind.out ./bin/main_debug completo 100 --max 1000 --sin-archivo
```

```bash
callgrind_annotate ResultadosProfiler/callgrind.out
```

El costo se separa por archivo: las filas `include/graph.hpp:hasRestrictedSpanningTree` son el código del `DSU` metido *inline* en esa función. Con `kcachegrind` se ve el mismo archivo en forma gráfica.

## 4. perf

Solo Linux. Es el de menor sobrecosto. Usa el mismo `bin/main_debug`:

```bash
perf record -g -o ResultadosProfiler/perf.data ./bin/main_debug completo 200 --max 10000 --sin-archivo
```

```bash
perf report -i ResultadosProfiler/perf.data
```
