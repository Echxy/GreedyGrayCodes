# Cosas

## Situación inicial del algoritmo

### Contexto

Sea $ ALG $ el algoritmo que tenemos en *main.cpp* desarrollado en el paper de polytopes. Tenemos que  $ALG$ toma un grafo $G$ como input y retorna una lista de todos los árboles generadores de este en una lista que cumple con ser código de Grey. Adicionalmente este algoritmo depende de dos decisiones previas que se toma como "hiperparametros"

- $T$: El árbol inicial
- $\pi$: el enconding decidido para las aristas del grafo.

Dado lo anterior la denotación del algoritmo se hará como
$ALG_G(T,\pi)$ para mostrar una inicialización del algorimto en cuestión.

### Teoría del "configuración correcta"

Dado que se desea la búsqueda de un listado que además de código de Grey también cumple de condición de Pivote, queremos saber si es que $ALG$ puede retornar una lista que cumpla esto. 

Previamente, usando algoritmos como los vistos en *pivot.cpp* y *pivotebeta.cpp* se vió que para el completo $K_4$ si existe una configuración que retorne una lista con pivote. Por otro lado en el grafo $K_5$ se vió que esta configuración no existe. 

Sin embargo, este fue realizado de probando todos los $T$ iniciales posibles. Esto se hace realizando primero una iteración de $ALG(T,\pi)$ y luego usando el output $L$ y realizando un $\forall T \in L$. Esto nos lleva a la duda:

> Basta Con solo eso? Nos descarta también todos los enconding posibles?

Para ello se va a realizar la prueba. Dentro de la familia de Grafos completos $K_n$ ya que sabemos que se pueden enumerar con pivote con otro algoritmo si es que es imposible sin importar $T$ ni $\pi$.

### Que procede?

Para probar o no esta teoría vamos a ir exhaustivamente para casos pequeños $K_4$, $K_5$ y $K_6$ ya que la cantidad de casos no llega a un número ridiculo. Para esto vamos a llevar el formato del encoding a un archivo leible para hacer en masa el proceso.

Para esto son creadas múltiples funciones. Entre ellas tenemos *generatePermutationsKn* Para a crear un archivo de .txt que posea todas las permutaciones en una lista de las aristas. Luego tenemos varias otras funciones en un archivo llamado *EncodingPivot.cpp* Dentro de este archivo tenemos 2 funciones que trabajan en cada capa del problema. Primero es *SPTgen(vector\<Edge\> G, int n)* que recibe un encoding y con él reporta una lista de todos los spanning trees dado el enconding, esto lo logra simplemente corriendo el algoritmo $ALG_G$ usando un árbol incial cualquier dado que solo se quiere la lista. Luego tenemos *Pivot_check(vector\<Edge\> G, int n)* el cual verifica la pregunta $ \exists T $ tq $ALG_G(T,\pi)$ genera una lista Grey Code pivote. Con ambas el seudocódigo en main es:

```
SPTgen:

n <- numero de vertices
G <- encoding de grafo

retorna  la lista de ALG(t0,G)
siendo t0 primer árbol lexicograficamente


----------------------
pivot_check:

n <- numero de vertices
G <- encoding de grafo

lista <- SPTgen(G,n)

bool exito <- false

for t in lista

    ret <- ALG(t,G)

    si ret es un grey code pivote
        exito <- true
        print (t )
------------------------------------

main:

n <- numero de vertices
P <- lista de permutaciones

for p in P:
    G = null
    for e in p 
        G += p
    bool exito <- pivot_check(G,n)

    print ( exito )


```


Notar que el testeo de estos casos es intenso ya que la cantidad de encodings es la cantidad de permutaciones de una lista tamaño $|E|$ y por el número de cayley la cantidad de árboles es  $n^{n-2}$ por ende la cantidad de veces que se compila $ALG$ es $O(m! n^{n-2})$. Para esta compilación se realizan checkeos de que efectimante todo árbol sea árbol y que las transiciones sea de pivote. 

### Resultados

Para el checkeo de todo se crea el documento *pivotTest.cpp* para poder probar y retornar la lista de árboles escogiendo manualmente un encoding y t0 a mano. También se edita *EncodingPivot.cpp* Para retornar un documento de texto que liste todos los resultados exitosos, ya que inesperadamente si hubo.

