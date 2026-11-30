# Inteligencia Artificial

**Álvaro Pérez Ramos** · Grado en Ingeniería Informática · Universidad de La Laguna · 3.º curso · 2024-25

Prácticas de búsqueda en espacios de estados, programadas en **C++17** y compiladas con `make`.

## Prácticas

| Práctica | Problema | Algoritmos |
|---|---|---|
| [Práctica 1](Practica_1/) | Búsqueda de caminos en grafos no dirigidos leídos de fichero | **BFS** y **DFS** (recursivo e iterativo), BFS sin memoria y BFS con varios arranques; muestra el árbol generado y los nodos inspeccionados |
| [Práctica 2](Practica_2/) | Salida de un laberinto en cuadrícula (`1` = pared, `3` = entrada, `4` = salida) | **A\*** con heurística **Manhattan** y **euclídea**, con comparación de los resultados |

Cada práctica tiene dos versiones:

- `V1/`: la versión entregada.
- `Modi/`: la versión con la modificación pedida en la sesión de evaluación.

## Compilación y ejecución

```bash
cd Practica_N/Modi      # o V1
make
./bin/<ejecutable> <fichero de entrada>
```

Los grafos de ejemplo están en `Practica_1/*/Grafos/` y los laberintos en `Practica_2/M_*.txt`.
