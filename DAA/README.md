# Diseño y Análisis de Algoritmos

**Álvaro Pérez Ramos** · `alu0101574042@ull.edu.es`
Grado en Ingeniería Informática · Universidad de La Laguna · 3.º curso · 2024-25

Prácticas de la asignatura en **C++** con **CMake**: desde simuladores y paradigmas clásicos (Divide y Vencerás, programación dinámica) hasta metaheurísticas y algoritmos exactos para problemas NP-difíciles.

## Prácticas

| # | Práctica | Contenido |
|---|---|---|
| P02 | [Simulador de la máquina RAM](p02/) | Intérprete de programas RAM (`LOAD`, `STORE`, `ADD`, `JUMP`, `JZERO`…) con cintas de entrada y salida y distintos modos de direccionamiento |
| P03 | [Framework de Divide y Vencerás](p03/) | Clase abstracta genérica de DyV con cuatro instancias: MergeSort, QuickSort, búsqueda binaria y Torres de Hanói |
| P04 | [Problema del Viajante (TSP)](p04/) | Fuerza bruta, programación dinámica (Held-Karp), voraz y un método mixto; generador de instancias y tabla comparativa con límite de tiempo por algoritmo |
| P05 | [VRPT-SWTS](p05/) | Rutas de vehículos para recogida de residuos con estaciones de transferencia: construcción con **GRASP** y mejora con **GVNS** y búsquedas locales, con mapas en gnuplot |
| P06 | [Máxima diversidad (B&B)](p06/) | *Maximum Diversity Problem*: voraz, **GRASP**, búsqueda local y **ramificación y poda** |

Las prácticas P02–P04 se hicieron en pareja con **Gerard Antony Caramazza Vilá**. Los enunciados están en el PDF de cada práctica (en `doc/` en P05 y P06).

## Compilación

```bash
cd pNN
cmake -S . -B build
cmake --build build
```

| Práctica | Ejecutable |
|---|---|
| P02 | `ram_simulator` |
| P03 | `DivideAndCroquer` |
| P04 | `tsp_algorithms` |
| P05 | `VRPT-SWTS` (uso: `-s <instancia>` o `-b <directorio>`; ver `-h`) |
| P06 | `BampB` |
