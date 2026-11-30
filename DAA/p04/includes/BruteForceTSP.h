/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Diseño y Análisis de Algoritmos
 * Curso: 3º
 * Práctica 4. Experimentación con Programación Dinámica
 *
 * @authors
 *   Gerard Antony Caramazza Vilá <alu0101229775@ull.edu.es>
 *   Álvaro Pérez Ramos <alu0101574042@ull.edu.es>
 *
 * @date 18/03/2025
 *
 * @file BruteForceTSP.h
 * @brief Implementa la solución por fuerza bruta para el TSP.
 *
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#ifndef BRUTE_FORCE_TSP_H
#define BRUTE_FORCE_TSP_H

#include "TSPAlgorithm.h"
#include <vector>
#include <limits>

/**
* @brief Implementa la solución por fuerza bruta para el TSP.
*
* La clase BruteForceTSP realiza una búsqueda exhaustiva de todas las permutaciones
* para encontrar la ruta de menor coste.
*/
class BruteForceTSP : public TSPAlgorithm {
public:
  /**
  * @brief Resuelve el TSP utilizando el algoritmo de fuerza bruta.
  *
  * @param graph El grafo que representa la instancia del TSP.
  * @param time_limit Límite de tiempo en la unidad definida en TimeUnit.h para la ejecución.
  * @return Un par con la mejor ruta encontrada y el tiempo de ejecución en la unidad definida en TimeUnit.h.
  */
  std::pair<std::vector<int>, long long> Solve(const Graph &graph, long long time_limit) override;

private:
  /**
  * @brief Genera recursivamente todas las permutaciones de ciudades para evaluar la ruta óptima.
  *
  * Se fija la primera ciudad para evitar ciclos redundantes.
  *
  * @param graph El grafo que representa la instancia del TSP.
  * @param current_route Ruta actual en evaluación.
  * @param best_route Referencia a la mejor ruta encontrada hasta el momento.
  * @param best_distance Referencia a la distancia mínima encontrada.
  * @param start_time Momento de inicio de la ejecución.
  * @param time_limit Límite de tiempo en la unidad definida en TimeUnit.h.
  */
  void Permute(const Graph &graph, std::vector<int> &current_route, std::vector<int> &best_route,
              double &best_distance, const std::chrono::steady_clock::time_point &start_time,
              long long time_limit);
};

#endif  // BRUTE_FORCE_TSP_H
 