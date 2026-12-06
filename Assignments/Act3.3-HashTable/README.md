# Hash tables
## ¿Por qué sin lápidas fallan búsquedas de alumnos que sí están inscritos? ¿Por qué en encadenamiento no pasa?

En sondeo lineal `buscar` se detiene en la primera casilla VACIA, así que al borrar una matrícula del medio de un bloque sin dejar lápida, las que estaban después quedan inalcanzables (en el paso 3 fallan 5 de 6 búsquedas). En encadenamiento cada matrícula vive en su propia lista y eliminar solo quita ese nodo, sin afectar a las demás.

## En el paso 3, buscar A01287161 (que se dio de baja) cuesta muchos sondeos. ¿Por qué? ¿Qué pasaría si hubiera cientos de bajas?

Su casilla de partida es la 10 y el bloque de ocupadas y BORRADAS llega hasta la 29, así que recorre de la 10 a la 30 (la primera VACIA): 21 sondeos para decir "no está". Con cientos de bajas las lápidas nunca vuelven a ser VACIAS, los bloques crecen y las búsquedas tienden a recorrer toda la tabla; el rehash las elimina.

## Qué habría pasado en el paso 4 con A00846007 si insertar usara la primera lápida sin seguir buscando?

A00846007 ya estaba en la casilla 18, y su casilla de partida (17) era la lápida de A01287044. Se habría guardado de nuevo en la 17 y quedaría duplicada; como `insertar` sigue buscando, la encuentra en la 18 tras 2 sondeos y la rechaza.

## Con α = 0.90, ¿cuál método se degrada más y por qué? ¿Qué cambia con m = 67?

Se degrada más el sondeo lineal (2.82 sondeos contra 1.54 comparaciones, con un bloque de 26 casillas) por el agrupamiento primario: cada colisión ocupa una casilla de otra matrícula y los bloques se juntan. Con m = 67 (α = 0.42) casi se igualan: 1.18 sondeos contra 1.11 comparaciones.

## Qué hace buena o mala a una función hash para matrículas? Usa los datos de tu tabla.

Es buena si reparte uniformemente y el patrón numérico de las matrículas no se vuelve un patrón de casillas: `número mod 31` deja un bloque de 26 porque las matrículas son casi consecutivas, y la polinomial base 31 con m = 31 solo depende del último dígito (21 listas vacías, lista de 7) porque 31 mod 31 = 0. La del primo reparte mejor con m = 31 (bloque de 10, 13 listas vacías), pero con m = 67 no gana (bloque de 5 contra 3).
