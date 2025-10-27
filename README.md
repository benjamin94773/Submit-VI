# Algoritmos Paralelos en C++ con OpenMP

## Autores

- **Benjamin Ortiz**
- **Marco Riascos**
- **Julian Galvis**
- **Rui Yu Lei Wu**

## Descripción

Este proyecto implementa algoritmos paralelos fundamentales usando OpenMP en C++:

### Parte I: Algoritmos de Ordenamiento
1. **Bubble Sort** - Versión secuencial y paralela (Odd-Even Transposition Sort)
2. **Quick Sort** - Versión secuencial y paralela con recursión paralela
3. **Merge Sort** - Versión secuencial y paralela con divide-and-conquer

### Parte II: Algoritmos Paralelos de Diseño
1. **Parallel Maximum** - Encuentra el valor máximo en un arreglo con 4 métodos
2. **Prefix Sum (SCAN)** - Calcula las sumas acumuladas usando el algoritmo de Blelloch

## Estructura del Proyecto

```
submit6/
├── Algoritmos/
│   ├── bubble_sort.cpp       # Bubble Sort secuencial y paralelo
│   ├── quick_sort.cpp        # Quick Sort secuencial y paralelo
│   └── merge_sort.cpp        # Merge Sort secuencial y paralelo
├── Algoritmos2/
│   ├── parallel_maximum.cpp  # Algoritmo de máximo paralelo
│   ├── parallel_maximum.md   # Documentación teórica
│   ├── prefix_sum_scan.cpp   # Algoritmo Prefix Sum
│   └── prefix_sum_scan.md    # Documentación teórica
├── informe_completo.tex      # Informe LaTeX completo
└── README.md                 # Este archivo
```

## Entorno de Ejecución

Todos los programas fueron ejecutados en un contenedor Docker con las siguientes herramientas:

```bash
docker run -it -v "${PWD}:/home/japeto/app:rw" -w /home/japeto/app japeto/parallel-tools:v64 bash
```

Este contenedor incluye:
- Compilador g++ con soporte OpenMP
- Herramientas de análisis paralelo
- Bibliotecas necesarias para desarrollo paralelo

## Compilación

### Algoritmos de Ordenamiento

```bash
cd Algoritmos
g++ -fopenmp bubble_sort.cpp -o bubble_sort
g++ -fopenmp quick_sort.cpp -o quick_sort
g++ -fopenmp merge_sort.cpp -o merge_sort
```

### Algoritmos Paralelos

```bash
cd Algoritmos2
g++ -fopenmp parallel_maximum.cpp -o parallel_maximum
g++ -fopenmp prefix_sum_scan.cpp -o prefix_sum_scan
```

### Compilar todos los programas

```bash
# Desde la raíz del proyecto
g++ -fopenmp Algoritmos/bubble_sort.cpp -o Algoritmos/bubble_sort
g++ -fopenmp Algoritmos/quick_sort.cpp -o Algoritmos/quick_sort
g++ -fopenmp Algoritmos/merge_sort.cpp -o Algoritmos/merge_sort
g++ -fopenmp Algoritmos2/parallel_maximum.cpp -o Algoritmos2/parallel_maximum
g++ -fopenmp Algoritmos2/prefix_sum_scan.cpp -o Algoritmos2/prefix_sum_scan
```

## Ejecución

### Algoritmos de Ordenamiento

```bash
cd Algoritmos
./bubble_sort
./quick_sort
./merge_sort
```

Cada programa:
- Prueba con múltiples tamaños de arreglos
- Mide tiempos secuenciales y paralelos
- Calcula el speedup automáticamente
- Verifica que el ordenamiento sea correcto

### Parallel Maximum

```bash
cd Algoritmos2
./parallel_maximum

# El programa solicitará:
# Ingrese el tamaño del arreglo: 8
# Genera automáticamente valores aleatorios (0-999)
# Salida: Valor máximo encontrado con 4 métodos diferentes
```

Métodos implementados:
1. OpenMP Reduction (`#pragma omp reduction`)
2. Tree Reduction (reducción en árbol manual)
3. Parallel Sections (secciones paralelas)
4. Explicit Barriers (barreras explícitas)

### Prefix Sum (SCAN)

```bash
cd Algoritmos2
./prefix_sum_scan

# El programa solicitará:
# Ingrese el tamaño del arreglo: 8
# Genera automáticamente valores aleatorios (1-100)
# Salida: Arreglo con sumas acumuladas
```

Métodos implementados:
1. Blelloch Scan (Upsweep + Downsweep) - Óptimo
2. Divide & Conquer (divide y conquistarás)
3. Sequential (secuencial para comparación)

## Características Técnicas

### Algoritmos de Ordenamiento

- **Medición de Tiempos**: Uso de `<chrono>` para mediciones precisas
- **Cálculo de Speedup**: `Speedup = T_secuencial / T_paralelo`
- **Cálculo de Eficiencia**: `Eficiencia = (Speedup / N_threads) × 100%`
- **Verificación**: Comprueba que los arreglos estén correctamente ordenados

**Estrategias de Paralelización:**
- **Bubble Sort**: Odd-Even Transposition Sort con fases alternas
- **Quick Sort**: Paralelización de llamadas recursivas (limitada por profundidad)
- **Merge Sort**: Paralelización de divide-and-conquer (limitada por profundidad)

### Parallel Maximum

- **Sincronización**: ⌈log₂(N)⌉ pasos
- **Complejidad**: O(N) trabajo, O(log N) span
- **Entrada**: Usuario ingresa tamaño N → genera arreglo aleatorio (0-999)

| N | Pasos de Sincronización |
|---|------------------------|
| 8 | 3 |
| 16 | 4 |
| 1000 | 10 |

### Prefix Sum (SCAN)

- **Sincronización**: 2·⌈log₂(N)⌉ pasos (Upsweep + Downsweep)
- **Complejidad**: O(N) trabajo, O(log N) span
- **Entrada**: Usuario ingresa tamaño N → genera arreglo aleatorio (1-100)

| N | Pasos de Sincronización |
|---|------------------------|
| 8 | 6 (3 upsweep + 3 downsweep) |
| 16 | 8 (4 upsweep + 4 downsweep) |
| 1000 | 20 (10 upsweep + 10 downsweep) |

## Resultados de Rendimiento

### Speedup de Ordenamiento (Sistema con 16 threads)

| Algoritmo | Tamaño | Speedup | Eficiencia |
|-----------|--------|---------|------------|
| Bubble Sort | 10,000 | 2.324x | 14.52% |
| Quick Sort | 500,000 | 1.136x | 7.10% |
| Merge Sort | 500,000 | 1.830x | 11.44% |

**Nota**: El speedup real depende del número de núcleos disponibles y la carga del sistema.

## Documentación Completa

### Archivos Markdown
- **`Algoritmos2/parallel_maximum.md`** - Diseño, pseudocódigo y análisis del algoritmo de máximo paralelo
- **`Algoritmos2/prefix_sum_scan.md`** - Diseño, pseudocódigo y análisis del algoritmo Prefix Sum

## Requisitos

- **Compilador**: g++ con soporte OpenMP (flag `-fopenmp`)
- **Sistema Operativo**: Linux, macOS, o Windows con MinGW/MSVC
- **OpenMP**: Versión 2.0 o superior
- **C++ Standard**: C++11 o superior

