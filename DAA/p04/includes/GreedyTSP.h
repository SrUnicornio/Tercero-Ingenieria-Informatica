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
 * @file GreedyTSP.h
 * @brief Implementa la solución voraz para el TSP.
 *
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#ifndef GREEDY_TSP_H
#define GREEDY_TSP_H

#include "TSPAlgorithm.h"

/**
* @brief Implementa la solución voraz para el TSP usando la heurística del vecino más cercano.
*/
class GreedyTSP : public TSPAlgorithm {
public:
  /**
  * @brief Resuelve el TSP utilizando el algoritmo voraz.
  *
  * @param graph El grafo que representa la instancia del TSP.
  * @param time_limit Límite de tiempo en la unidad definida en TimeUnit.h.
  * @return Un par con la ruta obtenida y el tiempo de ejecución en la unidad definida en TimeUnit.h.
  */
  std::pair<std::vector<int>, long long> Solve(const Graph &graph, long long time_limit) override;
};

#endif  // GREEDY_TSP_H
 