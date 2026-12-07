# Evidencia 4 – Actividad Integral de Estructuras de Datos de Red y de Conjuntos
### La importancia y eficiencia de las estructuras de red (grafos) y de conjuntos (tablas hash) en esta situación problema, y por qué la tabla hash es mejor opción que un vector o un BST para encontrar los vértices por nombre.
La tabla hash es una estructura de datos que permite almacenar y recuperar elementos en O(1) en promedio. Esto lo hace especialmente útil para encontrar vértices por nombres, ya que estos nos dan acceso de manera eficiente a los datos asociados entre ellos. Una busqueda de árbol en su caso promedio es de O(log n); en el peor O(n). En definitiva, la tabla hash es más eficiente que un vector o un BST para encontrar vértices por nombre, ya que permite acceder a los datos de manera más rápida y eficiente.

### Una tabla de complejidad (mejor, promedio y peor caso cuando aplique) de lo que usaste: búsqueda e inserción en la tabla hash, rehash, lista vs. matriz de adyacencias, BFS, DFS, Dijkstra con heap vs. con arreglo, y el algoritmo de ordenamiento.
| Algoritmo | Mejor caso | Caso promedio | Peor caso |
| --- | --- | --- | --- |
| Búsqueda en tabla hash | O(1) | O(1) | O(n) |
| Inserción en tabla hash | O(1) | O(1) | O(n) |
| Rehash | O(n) | O(n) | O(n) |
| Lista de adyacencias | O(1) | O(1) | O(n) |
| Matriz de adyacencias | O(1) | O(1) | O(n^2) |
| BFS | O(V + E) | O(V + E) | O(V + E) |
| DFS | O(V + E) | O(V + E) | O(V + E) |
| Dijkstra con heap | O((V + E) log V) | O((V + E) log V) | O((V + E) log V) |
| Dijkstra con arreglo | O(V^2) | O(V^2) | O(V^2) |
| Heap sort | O(n log n) | O(n log n) | O(n log n) |

### Tu predicción contra el resultado en la opción 1, la opción 4 y el experimento B.3.
La predición entre que iba a ser mejor; si la base polinomial o el primer caracter mod m, era que la base polinomial iba a ser mejor, ya que es un método más robusto y menos propenso a colisiones; sobre todo con estos elementos, en donde por la cantidad de elementos, sabemos que habrán colisiones (27 letras del abecedario contra 85 elementos). La base polinomial es más robusta y menos propensa a colisiones, ya que toma en cuenta todos los caracteres de la cadena y no solo el primer caracter.

Una vez ya corrida el programa, lo pudimos comprobar efectivamente:
```
polinomial base 31:
  m final = 197, n = 85, alpha = 0.431472
  casillas vacias = 127, lista mas larga = 3, rehashes = 4
  comparaciones promedio (busqueda exitosa) = 1.2

primer caracter mod m:
  m final = 197, n = 85, alpha = 0.431472
  casillas vacias = 176, lista mas larga = 15, rehashes = 4
  comparaciones promedio (busqueda exitosa) = 3.64706
```

### Respuestas a:
- ¿Por qué BFS no sirve para encontrar la ruta más corta en este grafo? ¿En qué caso sí serviría?
BFS no sirve para encontrar la ruta más corta en este grafo porque el grafo es ponderado, es decir, las aristas tienen pesos diferentes (distancias en km/tiempo en horas). BFS solo encuentra la ruta más corta en términos de número de aristas, no en términos de peso total. BFS sí serviría para encontrar la ruta más corta en un grafo no ponderado, donde todas las aristas tienen el mismo peso. 

- ¿Por qué es importante que el grafo sea dirigido? Usa el caso Barcelona ↔ Sevilla.
Debido a que las rutas entre ciudades son unidireccionales, si no tomamos el grafo fuera dirigido, habrá una ruta directa de Barcelona a Sevilla pero no hay una ruta directa de Sevilla a Barcelona, o vise versa. Un grafo no dirigido nos daría la impresión incorrecta de que podemos viajar en ambas direcciones. Adentrandonos un poco más a la matemática y mencionandolo de manera formal, tendríamos una topología incorrecta, ya que no se cumpliría la propiedad de simetría, es decir, si existe una arista de A a B, también debe existir una arista de B a A.

- Según el archivo, Marseille → Lyon mide 314 km en tren y 180 km en carro. ¿Crees que el dato es correcto? ¿Cómo afecta un dato erróneo a las rutas que calcula tu programa y qué podrías hacer al respecto?
Con el dataset, lo máximo que pudieramos hacer es intentar validar con los demas datos; confiando plenamente que fueron obtenidos de fuentes distintas a estos datos. Es decir, checar la consistencia entre los datos para ni siquiera poder comprobar la veracidad total de los datos. Haciendo una busqueda en internet, efectivamente, el dato es erroneo. Esto afecta a básicamente todo el mapa de rutas; alterando sobre todo el algoritmo de Dijkstra, arrojando valores incorrectos.  

- Si el archivo tuviera 50,000 ciudades y 500,000 conexiones, ¿qué partes de tu programa cambiarías y por qué?
Intentaría regresar a la serialización de datos y el poder hacer una función de hashing libre de colisiones. Con 50,000 ciudades y 500,000 conexiones, la eficiencia de la tabla hash se vuelve crucial. En cuestión de grafos, haría uso de A* para encontrar la ruta más corta ya que es más eficiente y tambien garantiza hallar la ruta más corta en grafos ponderados.

### Tu experiencia con la IA: el caso concreto en que se equivocó, cómo lo detectaste y lo corregiste, y una respuesta honesta a: ¿aprendí a resolverlo o me lo resolvieron? ¿Qué harías diferente?
En una de las secciones, le pedi a la IA que me cambiara una función que se tenía que usar en la parte B. La IA lo hizo, pero me rompió la parte A; llegando a una excepción de puntero nulo. Esto lo detecté al correr el programa y ver que no funcionaba correctamente. Lo corregí revisando el código y viendo que la función que me había cambiado la IA estaba siendo usada en otra parte del programa, por lo que tuve que revertir los cambios y hacer los cambios manualmente.