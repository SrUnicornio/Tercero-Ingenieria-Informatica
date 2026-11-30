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
 * @file TSPAlgorithm.cc
 * @brief Implementación de funciones auxiliares para algoritmos TSP.
 *
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#include "TSPAlgorithm.h"

double TSPAlgorithm::CalculateRouteDistance(const Graph &graph, const std::vector<int> &route) const {
  double total_distance = 0.0;
  if (route.empty()) {
    return total_distance;
  }
  for (size_t i = 0; i < route.size() - 1; ++i) {
    total_distance += graph.GetDistance(route[i], route[i + 1]);
  }
  // Regresa a la ciudad de origen
  total_distance += graph.GetDistance(route.back(), route.front());
  return total_distance;
}
 