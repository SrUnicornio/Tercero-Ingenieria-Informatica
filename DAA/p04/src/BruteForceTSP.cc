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
 * @file BruteForceTSP.cc
 * @brief Implementación del algoritmo de fuerza bruta para resolver el TSP.
 *
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#include "BruteForceTSP.h"
#include "TimeUnit.h"
#include <algorithm>
#include <chrono>

std::pair<std::vector<int>, long long> BruteForceTSP::Solve(const Graph &graph, long long time_limit) {
  auto start_time = std::chrono::steady_clock::now();
  int num_cities = graph.GetNumCities();
  std::vector<int> current_route(num_cities);
  for (int i = 0; i < num_cities; ++i) {
    current_route[i] = i;
  }
  std::vector<int> best_route = current_route;
  double best_distance = CalculateRouteDistance(graph, current_route);

  Permute(graph, current_route, best_route, best_distance, start_time, time_limit);

  // Se agrega la ciudad de origen al final para cerrar el ciclo
  if (!best_route.empty()) {
    best_route.push_back(best_route[0]);
  }

  auto end_time = std::chrono::steady_clock::now();
  auto duration_ms = std::chrono::duration_cast<time_unit>(end_time - start_time).count();

  return {best_route, duration_ms};
}

void BruteForceTSP::Permute(const Graph &graph, std::vector<int> &current_route, std::vector<int> &best_route,
                            double &best_distance, const std::chrono::steady_clock::time_point &start_time,
                            long long time_limit) {
  auto current_time = std::chrono::steady_clock::now();
  if (std::chrono::duration_cast<time_unit>(current_time - start_time).count() > time_limit) {
    return;
  }
  // Se fija la ciudad inicial (índice 0) y se permutan las restantes.
  // int n = current_route.size();  // Tamañano de la ruta
  double current_distance = CalculateRouteDistance(graph, current_route);
  if (current_distance < best_distance) {
    best_distance = current_distance;
    best_route = current_route;
  }
  // Ordena las ciudades (excepto la primera) para generar permutaciones en orden lexicográfico.
  std::sort(current_route.begin() + 1, current_route.end());
  while (std::next_permutation(current_route.begin() + 1, current_route.end())) {
    current_time = std::chrono::steady_clock::now();
    if (std::chrono::duration_cast<time_unit>(current_time - start_time).count() > time_limit) {
      break;
    }
    current_distance = CalculateRouteDistance(graph, current_route);
    if (current_distance < best_distance) {
      best_distance = current_distance;
      best_route = current_route;
    }
  }
}
 