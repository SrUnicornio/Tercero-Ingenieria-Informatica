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
 * @file DynamicProgrammingTSP.hpp
 * @brief Implementa la solución por programación dinámica (algoritmo Held-Karp) para el TSP.
 *
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#ifndef DYNAMIC_PROGRAMMING_TSP_H
#define DYNAMIC_PROGRAMMING_TSP_H

#include "TSPAlgorithm.h"
#include <vector>
#include <limits>

/**
* @brief Implementa la solución por programación dinámica para el TSP.
*
* La clase DynamicProgrammingTSP utiliza memoización para resolver el TSP de forma exacta.
*/
class DynamicProgrammingTSP : public TSPAlgorithm {
public:
  /**
  * @brief Resuelve el TSP utilizando programación dinámica.
  *
  * @param graph El grafo que representa la instancia del TSP.
  * @param time_limit Límite de tiempo en la unidad definida en TimeUnit.h para la ejecución.
  * @return Un par con la ruta (en esta versión se devuelve la ciudad inicial) y el tiempo de ejecución.
  */
  std::pair<std::vector<int>, long long> Solve(const Graph &graph, long long time_limit) override;
};

#endif  // DYNAMIC_PROGRAMMING_TSP_H
 