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
 * @file GreedyTSP.cc
 * @brief Implementación del algoritmo voraz para resolver el TSP.
 *
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#include "GreedyTSP.h"
#include "TimeUnit.h"
#include <chrono>
#include <vector>
#include <limits>

std::pair<std::vector<int>, long long> GreedyTSP::Solve(const Graph &graph, long long time_limit) {
  auto start_time = std::chrono::steady_clock::now();
  int num_cities = graph.GetNumCities();
  std::vector<bool> visited(num_cities, false);
  std::vector<int> route;
  route.reserve(num_cities);
  
  int current_city = 0;  // Se parte de la ciudad de índice 0.
  route.push_back(current_city);
  visited[current_city] = true;
  
  for (int count = 1; count < num_cities; ++count) {
    auto current_time = std::chrono::steady_clock::now();
    if (std::chrono::duration_cast<time_unit>(current_time - start_time).count() > time_limit) {
      break;
    }
    int next_city = -1;
    double min_distance = std::numeric_limits<double>::max();
    for (int city = 0; city < num_cities; ++city) {
      if (!visited[city]) {
        double distance = graph.GetDistance(current_city, city);
        if (distance < min_distance) {
          min_distance = distance;
          next_city = city;
        }
      }
    }
    if (next_city == -1) break;
    route.push_back(next_city);
    visited[next_city] = true;
    current_city = next_city;
  }

  // Se agrega el retorno a la ciudad de origen para cerrar el ciclo
  if (!route.empty()) {
    route.push_back(0);
  }
  
  auto end_time = std::chrono::steady_clock::now();
  auto duration_ms = std::chrono::duration_cast<time_unit>(end_time - start_time).count();
  return {route, duration_ms};
}
 