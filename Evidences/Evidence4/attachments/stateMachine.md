```mermaid
graph TD
    A((Inicializar)) --> B{"¿Hay renglones válidos en EuropeCities2026.csv?"}
    B -->|No| Z((Finalizar con error))
    B -->|Sí| C["Construir el grafo y la tabla hash; mostrar resumen y descartes"]
    C --> D["Ordenar ciudades (Heap Sort) y ordenar los vecinos alfabéticamente"]
    D --> M{"¿Qué opción eliges? (1 a 5)"}
    M -->|Otro| M
    M -->|5| F((Finalizar con éxito))

    subgraph Ciudades [Opción 1: Ciudades en orden alfabético]
        direction TB
        C1["Predicción de posición de Málaga y Östersund"] --> C2["Heap Sort por nombre normalizado"]
        C2 --> C3["Guardar output607-1.out; mostrar comparaciones"]
    end

    subgraph Adyacencias [Opción 2: Lista de adyacencias]
        direction TB
        A1["Una línea por ciudad con vecinos en orden alfabético"] --> A2["Guardar output607-2.out; mostrar estadísticas hash"]
    end

    subgraph Recorridos [Opción 3: BFS y DFS]
        direction TB
        R1{"Pedir ciudad de inicio: ¿existe?"}
        R1 -->|No| R1
        R1 -->|Sí| R2["BFS con niveles y DFS en preorden"]
        R2 --> R3["Guardar output607-3.out y output607-4.out con No alcanzables"]
    end

    subgraph Rutas [Opción 4: Rutas entre dos ciudades]
        direction TB
        D1{"Pedir origen y destino: ¿existen y son distintas?"}
        D1 -->|No| D1
        D1 -->|Sí| D2["Pedir predicciones"]
        D2 --> D3["Dijkstra x4: tren/carro por km/minutos"]
        D3 --> D4{"¿Hay ruta por algún medio?"}
        D4 -->|No| D6["Mensaje: No hay ruta"]
        D4 -->|Sí| D5["Mostrar ruta, km, h:mm, tramos, contadores y contraste con la predicción"]
    end

    M -->|1| C1
    M -->|2| A1
    M -->|3| R1
    M -->|4| D1
    C3 --> M
    A2 --> M
    R3 --> M
    D5 --> M
    D6 --> M
```
