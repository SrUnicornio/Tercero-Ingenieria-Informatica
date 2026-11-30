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
 * @file TSPAlgorithm.h
 * @brief Define la interfaz base para algoritmos que resuelven el TSP.
 *
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#ifndef TSP_ALGORITHM_H
#define TSP_ALGORITHM_H

#include "graph.h"
#include <vector>
#include <chrono>

/**
* @brief Interfaz abstracta para la resolución del TSP.
*
* La clase TSPAlgorithm establece la función Solve que deben implementar
* las distintas estrategias (fuerza bruta, voraz y programación dinámica).
*/
class TSPAlgorithm {
public:
  /**
  * @brief Destructor virtual.
  */
  virtual ~TSPAlgorithm() {}

  /**
  * @brief Resuelve el TSP para un grafo dado.
  *
  * @param graph El grafo que representa la instancia del TSP.
  * @param time_limit_ms Límite de tiempo en milisegundos para la ejecución.
  * @return Un par con la ruta obtenida (vector de índices de ciudades) y el tiempo de ejecución.
  */
  virtual std::pair<std::vector<int>, long long> Solve(const Graph &graph, long long time_limit_ms) = 0;

  /**
  * @brief Calcula la distancia total de una ruta en el grafo.
  *
  * @param graph El grafo que representa la instancia del TSP.
  * @param route Ruta como vector de índices de ciudades.
  * @return Distancia total de la ruta (incluyendo el regreso a la ciudad de origen).
  */
  double CalculateRouteDistance(const Graph &graph, const std::vector<int> &route) const;
};

#endif  // TSP_ALGORITHM_H
 