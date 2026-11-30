```mermaid
graph TD
    A((Inicializar)) --> B{"¿Hay registros válidos en log607-3.json?"}
    B -->|No| Z((Finalizar con error))
    B -->|Sí| C[Construir el BST con el conteo por IP]
    C --> M{"¿Qué opción eliges? (1 a 5)"}
    M -->|Otro| M
    M -->|5| F((Finalizar con éxito))

    subgraph Ordenamiento [Opciones 1 y 2: Ordenamiento]
        direction TB
        P{"Predicción: con el doble de registros, ¿cómo crecen las comparaciones?"}
        P -->|Inválida| P
        P -->|Válida| O1["Insertar todo y extraer uno por uno<br/>1: MaxHeap / 2: MinHeap"]
        O1 --> O2["Guardar en out/output608-1.out o output608-2.out"]
        O2 --> O3["Mostrar tiempo, comparaciones, altura del heap<br/>y si coincidió con la predicción"]
    end

    subgraph Top10 [Opción 3: Top 10 de IPs]
        direction TB
        T1["Insertar los pares (IP, registros) del BST en un MaxHeap"]
        T1 --> T2["Extraer 10 (empate: IP menor primero)"]
        T2 --> T3["Mostrar lugar, IP, registros<br/>y empates fuera del lugar 10"]
    end

    subgraph Busqueda [Opción 4: Búsqueda por IP]
        direction TB
        I1{"Pedir IP: ¿formato válido?"}
        I1 -->|No| I1
        I1 -->|Sí| I2[Buscar en el BST]
        I2 --> I3["Mostrar apariciones (o sin registros),<br/>comparaciones, altura y ⌈log₂ n⌉"]
    end

    M -->|1 o 2| P
    M -->|3| T1
    M -->|4| I1
    O3 --> M
    T3 --> M
    I3 --> M
```
