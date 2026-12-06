# Act 3.3 – Tablas hash (Parte 2)

Build: `cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release` y `cmake --build build --config Release`.
Parte 2: `__release__/ActividadHashParte2.exe` (corre desde esta carpeta). Es un menu: cargar el csv (eligiendo funcion hash y m), insertar, eliminar, buscar, imprimir, estadisticas, rehash y comparar funciones hash. Las tres tablas (encadenamiento, sondeo y sondeo sin lapidas) se modifican juntas. Para guardar la salida de un escenario: `ActividadHashParte2.exe < pasos.txt > sondeo.out`.

## Predicciones (escribirlas ANTES de correr)

- **Paso 1** – ¿Cuál tendrá peor promedio de búsqueda?  _(pendiente)_
- **Paso 3** – ¿Cuántas búsquedas fallan sin lápidas?  _(pendiente)_

## Resultados observados

- Paso 1: promedio de búsqueda exitosa: encadenamiento 1.54, sondeo lineal 2.82 (bloque de 26 casillas).
- Paso 3: sin lápidas fallan 5 de las 6 búsquedas (las 5 matrículas que sí están, porque una baja dejó un hueco antes de ellas). La sexta, A01287161, se dio de baja y falla en ambos modos, pero con lápidas cuesta 21 sondeos y sin ellas 1.
- Paso 5: encadenamiento baja de 1.54 a 1.5; sondeo se queda en 2.82, y queda 1 lápida.
- Paso 2.2: si `insertar` tomara la primera BORRADA sin seguir hasta una VACIA, podría guardar una matrícula repetida que está más adelante en el bloque. Por eso se sigue hasta VACIA.

## Mi función hash

`hashPrimo` (`lib/hashPrimo.h`): hash multiplicativo. `número * 0x8A27A2E5CCDB8C5 (mod 2^64)`, luego los bits altos (`>> 32`) `mod m`.
El primo (60 bits) mezcla bien los bits; usar los bits altos evita que matrículas consecutivas caigan en casillas consecutivas, que es lo que forma bloques largos en `número mod m`.

| Función | m | Vacías (enc / sondeo) | Lista más larga | Bloque más largo |
|---|---|---|---|---|
| h(k) = número mod m | 31 | 14 / 3 | 4 | 26 |
| h(k) = número mod m | 67 | 42 / 39 | 2 | 3 |
| Polinomial base 31 (con la A) | 31 | 21 / 3 | 7 | 14 |
| Polinomial base 31 (con la A) | 67 | 42 / 39 | 2 | 6 |
| Multiplicativa con primo (la mía) | 31 | 13 / 3 | 4 | 10 |
| Multiplicativa con primo (la mía) | 67 | 45 / 39 | 2 | 5 |

Con m = 31 la mía reduce el bloque más largo de 26 a 10. Con m = 67 no gana (bloque 5 contra 3): con 28 matrículas es una muestra pequeña, no una prueba de que sea mejor.
