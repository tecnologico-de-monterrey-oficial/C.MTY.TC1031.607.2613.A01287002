## Project build
```bash
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

## Ejecución:
```bash
./__release__/evidences1-sorter.exe # Evidencia 1
./__release__/evidences2-sortlinear.exe # Evidencia 2
./__release__/evidences3-heapbst.exe # Evidencia 3 -> out/sorted607-3.json, out/ips607-3.txt
```

## ¿Dónde encontraré los resultados?
```sh
# Caso 1
out/output608.txt

# Caso 2
out/range607.txt
```

## Video 
Evidencia 1: https://youtu.be/SnY1bbvvrk8 
Evidencia 2: https://youtu.be/MnSjTV4Fkn4