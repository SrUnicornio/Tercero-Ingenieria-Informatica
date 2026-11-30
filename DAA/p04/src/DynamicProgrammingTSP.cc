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
 * @file DynamicProgrammingTSP.cc
 * @brief Implementación del algoritmo de programación dinámica (Held-Karp) para el TSP.
 *
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#include "DynamicProgrammingTSP.h"
#include "TimeUnit.h"
#include <chrono>
#include <unordered_map>
#include <tuple>
#include <algorithm>
#include <limits>

// Clave para la memoización: par de ciudad actual y conjunto de ciudades visitadas (representado como bitmask)
using StateKey = std::pair<int, int>;

// Especialización del hash para StateKey
namespace std {
template <>
struct hash<StateKey> {
  std::size_t operator()(const StateKey &k) const {
    return std::hash<int>()(k.first) ^ (std::hash<int>()(k.second) << 1);
  }
};
}  // namespace std

// Función auxiliar recursiva con memoización (algoritmo Held-Karp)
/**
 * @brief Función recursiva con memoización (algoritmo Held-Karp) que además almacena el siguiente
 *        nodo óptimo en cada estado para reconstruir la ruta.
 *
 * @param graph Instancia del grafo.
 * @param current Ciudad actual.
 * @param visited Bitmask que representa las ciudades visitadas.
 * @param memo Mapa para almacenar el coste óptimo de cada estado.
 * @param parent Mapa para almacenar el siguiente nodo óptimo para cada estado.
 * @param all_visited Valor cuando todas las ciudades han sido visitadas.
 * @param start_time Momento de inicio de la ejecución.
 * @param time_limit Límite de tiempo en milisegundos.
 * @return El coste mínimo desde el estado actual hasta volver a la ciudad de inicio.
 */
static double tsp_dp(const Graph &graph, int current, int visited,
                       std::unordered_map<StateKey, double> &memo,
                       std::unordered_map<StateKey, int> &parent,
                       int all_visited,
                       const std::chrono::steady_clock::time_point &start_time,
                       long long time_limit) {
  auto current_time = std::chrono::steady_clock::now();
  if (std::chrono::duration_cast<time_unit>(current_time - start_time).count() > time_limit) {
    return std::numeric_limits<double>::max();
  }

  if (visited == all_visited) {
    return graph.GetDistance(current, 0);  // Regresa a la ciudad de inicio
  }

  StateKey key = {current, visited};
  if (memo.find(key) != memo.end()) {
    return memo[key];
  }

  double min_cost = std::numeric_limits<double>::max();
  int best_next = -1;
  int num_cities = graph.GetNumCities();
  for (int city = 0; city < num_cities; ++city) {
    current_time = std::chrono::steady_clock::now();
    if (std::chrono::duration_cast<time_unit>(current_time - start_time).count() > time_limit) {
      return std::numeric_limits<double>::max();
    }
    if (!(visited & (1 << city))) {
      double cost = graph.GetDistance(current, city) +
                    tsp_dp(graph, city, visited | (1 << city), memo, parent, all_visited, start_time, time_limit);
      if (cost < min_cost) {
        min_cost = cost;
        best_next = city;
        parent[key] = best_next;  // Mejor ruta obtenida hasta ese momento
      }
    }
  }
  memo[key] = min_cost;
  if (best_next != -1) {
    parent[key] = best_next;
  }
  return min_cost;
}

std::pair<std::vector<int>, long long> DynamicProgrammingTSP::Solve(const Graph &graph, long long time_limit) {
  auto start_time = std::chrono::steady_clock::now();
  int num_cities = graph.GetNumCities();
  int all_visited = (1 << num_cities) - 1;
  std::unordered_map<StateKey, double> memo;
  std::unordered_map<StateKey, int> parent;

  // Calcula el coste óptimo usando Held-Karp y almacena la decisión óptima en 'parent'
  /*double best_cost = */tsp_dp(graph, 0, 1, memo, parent, all_visited, start_time, time_limit);

  // Reconstruir la ruta completa utilizando la información almacenada en 'parent'
  std::vector<int> best_route;
  int current = 0;
  int visited = 1;  // Solo se ha visitado la ciudad 0
  best_route.push_back(current);
  while (visited != all_visited) {
    StateKey key = {current, visited};
    // Si no se encuentra la entrada, se rompe el bucle
    if (parent.find(key) == parent.end())
      break;
    int next = parent[key];
    best_route.push_back(next);
    visited |= (1 << next);  // Marcar la ciudad 'next' como visitada
    current = next;
  }
  // Se agrega el retorno a la ciudad de origen
  if (!best_route.empty()) {
    best_route.push_back(0);
  }

  auto end_time = std::chrono::steady_clock::now();
  auto duration_ms = std::chrono::duration_cast<time_unit>(end_time - start_time).count();
  return {best_route, duration_ms};
}
 