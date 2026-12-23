# Medir el rendimiento

Todos los comandos se ejecutan **desde la carpeta `Polytopes/`**. Crear antes las carpetas de salida (ambas están en `.gitignore`); si alguna ya existe, se omite:

```bash
mkdir bin
```

```bash
mkdir ResultadosProfiler
```

Hay tres preguntas distintas y conviene no mezclarlas:

- **¿Cómo se comparan las dos versiones de `branching` en tiempo y memoria?** → `comparar.py`, que genera tablas y gráficos.
- **¿Cuánto tarda, a grandes rasgos?** → `rendimiento`, compilado sin profiler.
- **¿En qué función se va el tiempo?** → gprof, callgrind o perf. El profiler agrega sobrecosto, así que sus tiempos absolutos no sirven para comparar versiones.

## 1. Tablas y gráficos: `comparar.py`

Un solo comando compila, mide, y genera las tablas y los gráficos. Necesita Python 3.8 o superior y `matplotlib`:

```bash
pip install matplotlib
```

Prueba corta (segundos), para ver que todo funciona:

```bash
python herramientas/comparar.py --rapido
```

Medición completa (cerca de 6 minutos):

```bash
python herramientas/comparar.py
```

| Experimento | Qué queda fijo | Qué cambia |
|---|---|---|
| `densidad` | n = 300 y 10 000 árboles | p de 0,1 a 1,0 |
| `tamano` | p = 0,5 y 10 000 árboles | n de 100 a 800 |
| `arboles` | Un mismo grafo G(200; 0,5) | De 100 000 a 1 000 000 de árboles |

Los valores se cambian en el bloque `CONFIGURACIÓN` al inicio de `comparar.py`.

| Opción | Efecto |
|---|---|
| `--rapido` | Prueba corta; queda aparte, en `Resultados/comparacion_rapida/` |
| `--solo densidad\|tamano\|arboles` | Mide un solo experimento |
| `--solo-graficos` | Rehace tablas y gráficos sin medir |
| `--desde-cero` | Borra las mediciones anteriores y mide de nuevo (con `--solo`, solo las de ese experimento) |

Cada medición se guarda apenas termina. Si se corta (Ctrl+C) o se agregan puntos a la configuración, al volver a correr **solo se mide lo que falta**. Por eso hay que usar `--desde-cero` si cambia el código del algoritmo o el computador.

Todo queda en `Resultados/comparacion/`:

| Archivo | Contenido |
|---|---|
| `tablas.md`, `tablas.tex` | Las tres tablas, en Markdown y en LaTeX (requiere `booktabs`) |
| `<experimento>_tiempo` y `<experimento>_memoria` (`.png`, `.pdf`) | Los seis gráficos |
| `resumen_<experimento>.csv` | Medianas, mínimos y máximos por punto |
| `datos.csv` | Todas las mediciones sin procesar |
| `entorno.txt` | Procesador, sistema y compilador, para citarlos |

### Cómo se mide

- **Nunca se guarda la lista de árboles**: cada árbol se cuenta y se descarta.
- **Repeticiones:** 3 por punto; se reporta la mediana y la banda clara de los gráficos va del mínimo al máximo. En `densidad` y `tamano` cada repetición usa otro grafo aleatorio (semillas 1, 2 y 3; con p = 1 el grafo es siempre K_n). Las dos versiones reciben siempre los mismos grafos y se alterna cuál corre primero.
- **Tiempo:** solo el recorrido, sin crear el grafo. En `arboles` se hace un único recorrido por repetición y se anota el tiempo acumulado al pasar por cada cantidad.
- **Memoria:** el máximo de memoria dinámica que tiene pedida el algoritmo en un mismo momento (union-find, listas de pesos, pila, árbol actual). Se cuenta interceptando `new` y `delete`, así que es exacta y no depende del sistema operativo. No incluye el grafo, que se informa en su propia columna, ni el ejecutable y sus bibliotecas.
- La memoria corresponde a la parte recorrida: con 10 000 árboles el algoritmo solo alcanza a cambiar las primeras aristas, y las listas de pesos crecen cuando `beta` avanza.
- Conviene cerrar otros programas y, en un notebook, dejarlo enchufado.

## 2. Vistazo rápido: `rendimiento`

```bash
g++ -O3 -std=c++17 -Iinclude herramientas/rendimiento.cpp src/graph.cpp src/branching.cpp src/algoritmo.cpp src/branching_binario.cpp -o bin/rendimiento
```

```bash
./bin/rendimiento
```

Tarda cerca de un minuto. Corre cada grafo con las dos versiones de `branching` (lineal y binaria), muestra una tabla con la comparación y la guarda en `Resultados/rendimiento.csv`. Los grafos son:

| Grupo | Grafos | Árboles |
|---|---|---|
| `completo` (pequeños) | K6 a K9 | Todos |
| `completo` (grandes) | K50, K100, K200, K400 | Hasta 10 000 |
| `er_densidad` | n = 200 con p = 0,1 / 0,3 / 0,5 / 0,9 | Hasta 10 000 |
| `er_tamano` | p = 0,5 con n = 100 / 400 / 800 | Hasta 10 000 |

Los grafos aleatorios usan una semilla fija, así que son los mismos en cada corrida con el mismo compilador. Cada caso se repite 3 veces y se reporta la mediana. Las columnas `us` (microsegundos por árbol) son las que permiten comparar grafos distintos, y `mejora` es tiempo lineal / tiempo binario. No se mide la creación del grafo ni la escritura a disco.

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

### Comprobar que las dos versiones dan la misma lista

```bash
./bin/main completo 7 --salida Resultados/lineal
```

```bash
./bin/main completo 7 --branching binario --salida Resultados/binario
```

```bash
cmp Resultados/lineal/arboles.txt Resultados/binario/arboles.txt
```

`cmp` no muestra nada si son iguales. En Windows (cmd) se usa `fc Resultados\lineal\arboles.txt Resultados\binario\arboles.txt`. Con un grafo `er` hay que correr la segunda vez con `archivo Resultados/lineal/grafo.txt`, porque `er` genera un grafo nuevo en cada corrida.

## 3. gprof

Funciona en Linux y en Windows con MinGW. Se compila con `-pg`:

```bash
g++ -O3 -pg -no-pie -std=c++17 -Iinclude main.cpp src/graph.cpp src/branching.cpp src/algoritmo.cpp src/branching_binario.cpp -o bin/main_gprof
```

Al correrlo se crea `gmon.out` en la carpeta actual (se sobrescribe en cada corrida):

```bash
./bin/main_gprof completo 200 --max 10000
```

```bash
gprof -b -p bin/main_gprof gmon.out > ResultadosProfiler/k200.txt
```

En Windows el ejecutable es `bin/main_gprof.exe`. `-b` quita las explicaciones y `-p` deja solo la tabla por función; con `-q` en lugar de `-p` se ve quién llama a quién.

- Para perfilar la versión binaria se agrega `--branching binario` al correr `main` (vale también para callgrind y perf).
- Usar una corrida de al menos un segundo: gprof toma una muestra cada 0,01 s.
- Con `-O3`, `DSU::find`, `unite` y `rollback` quedan *inline*: su tiempo aparece sumado a la función que las llama. No conviene forzar `-fno-inline`, porque cambia mucho el programa que se mide. Para separarlas, usar callgrind.

## 4. callgrind (valgrind)

Solo Linux o WSL. Cuenta instrucciones en vez de tomar muestras, por lo que casi no varía entre corridas y sirve para comparar cambios pequeños. Es mucho más lento, así que conviene un caso chico.

```bash
g++ -O3 -g -std=c++17 -Iinclude main.cpp src/graph.cpp src/branching.cpp src/algoritmo.cpp src/branching_binario.cpp -o bin/main_debug
```

```bash
valgrind --tool=callgrind --callgrind-out-file=ResultadosProfiler/callgrind.out ./bin/main_debug completo 100 --max 1000
```

```bash
callgrind_annotate ResultadosProfiler/callgrind.out
```

El costo se separa por archivo: las filas `include/graph.hpp:hasRestrictedSpanningTree` son el código del `DSU` metido *inline* en esa función. Con `kcachegrind` se ve el mismo archivo en forma gráfica.

## 5. perf

Solo Linux. Es el de menor sobrecosto. Usa el mismo `bin/main_debug`:

```bash
perf record -g -o ResultadosProfiler/perf.data ./bin/main_debug completo 200 --max 10000
```

```bash
perf report -i ResultadosProfiler/perf.data
```
