## Project build
```bash
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

## Ejecución:
```bash
./__release__/partA.exe  # Evidencia 3.A
./__release__/partB1.exe # Evidencia 3.B1  -> out/ips607-3.txt, out/sorted607-3.txt, out/range607.txt
./__release__/partB2.exe # Evidencia 3.B2  -> out/output607-1.out, out/output607-2.out
```

## ¿Dónde encontraré los resultados?
```sh
# Caso 1
out/ips607-3.txt, out/sorted607-3.txt, out/range607.txt

# Caso 2
out/output607-1.out, out/output607-2.out
```

## Video 
Evidencia 1: https://youtu.be/SnY1bbvvrk8 
Evidencia 2: https://youtu.be/MnSjTV4Fkn4
Evidencia 3: https://youtu.be/9JIMMQBljXg