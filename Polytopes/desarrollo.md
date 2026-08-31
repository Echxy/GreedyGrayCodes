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


Notar que el crecimiento es tan grande de m! que el archivo "PermutacionesK6.txt" pesa sobre 290gb. Por ende la generación de permutaciones se mueve a main en **EncodingPivot.cpp**.

##### K4

En el archivo **ConfiguracionesPivoteK4** notamos que de un total de $m=6$ osea $6! = 720$ encondings de árboles. Tenemos que hay $504$ encodings los cuales tienen un árbol inicial que tal que $ALG(T,\pi)$ retorna un Grey Code de Pivote ($70\%$ de los encodings). Tenemos tambien $3288$ árboles inciales que son capaces. Esto sale de un total de $ 6! \cdot 4^{2}  = 11520$.  Es interesante notar que **Todos** los encodings donde primero van las aristas del vertice $0$, $ G = \{ (0,1),(0,2),(0,3), -------- \} $ son parte de esta lista. 

##### K5 

En el archivo **ConfiguracionesPivoteK5** notamos que de un total de $m=10$ osea $10! = 3628800$ encodings de árboles. Tenemos que hay $1560$ árboles los cuales cumplen $ALG(T,\pi)$ de pivote. Notar que esto del total es mucho menor $\frac{1560}{3628800} = 0.043\%$. Aquí tenemos $2640$ árboles iniciales de un total de $10! \cdot  5^{3}  = 4,536 × 10^8$. Tenemos que la cantidad de soluciones no aumenta exponencialmente como aumenta la cantidad de casos.


##### K6 
Para K6 tenemos que $m = 15$ y  $15! =  1,3 × 10^{12} $ lo cual ya no computacionalmente viable. Se probaron un millón de permutaciones esperando quizas un caso, pero aparte de tardarse sobre $5$ horas, calcular $15! \cdot 6^4$  no es viable. Entonces queda buscar algún patron en los resultados previos. 


##### Analisis.

En K4 es interesante notar que a lo largo de todos los árboles iniciales se visitan todos los $\binom{3}{6} = 20$ bitset posibles de árboles. En el caso de K5 solo tenemos $21$ bitsets de los $210$ posibles. En **arbolesK4K5.txt** están los resultados

