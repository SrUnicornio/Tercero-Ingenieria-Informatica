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
 * @file MixtoTSP.cc
 * @brief Implementación del algoritmo mixto para el TSP, combinando los métodos voraz y fuerza bruta.
 *
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#include "MixtoTSP.h"
#include "GreedyTSP.h"
#include <algorithm>
#include <limits>
#include <chrono>
#include <cmath>   // para std::ceil
#include <vector>

// Implementación del algoritmo MixtoTSP
std::pair<std::vector<int>, long long> MixtoTSP::Solve(const Graph &graph, long long time_limit_ms) {
  auto start_time = std::chrono::steady_clock::now();
  int n = graph.GetNumCities();
  if(n == 0) return {{}, 0};

  // Obtenemos la ruta completa utilizando el algoritmo Voraz.
  GreedyTSP greedy;
  auto greedy_result = greedy.Solve(graph, time_limit_ms);
  std::vector<int> greedy_route = greedy_result.first;
  // Si la ruta voraz cierra el ciclo (vuelve al inicio), se elimina la última repetición.
  if(!greedy_route.empty() && greedy_route.front() == greedy_route.back())
    greedy_route.pop_back();

  // Calculamos cuántos nodos se utilizarán en el prefijo (75% de n)
  int k = static_cast<int>(std::ceil(0.75 * n));
  if(k > n) k = n;

  // Definimos el prefijo como los primeros k nodos de la ruta voraz.
  std::vector<int> prefix(greedy_route.begin(), greedy_route.begin() + k);

  // Definimos el subproblema: el resto de los nodos (últimos n-k de la ruta voraz)
  std::vector<int> remainder;
  remainder.insert(remainder.end(), greedy_route.begin() + k, greedy_route.end());

  // Si no hay nodos en el subproblema, la solución es la ruta voraz con cierre.
  std::vector<int> full_route;
  if(remainder.empty()){
    full_route = greedy_route;
    full_route.push_back(full_route.front());
    auto end_time = std::chrono::steady_clock::now();
    long long duration_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time).count();
    return {full_route, duration_ms};
  }

  // Resolvemos el subproblema (Fuerza Bruta) en el conjunto 'remainder'
  // El subproblema consiste en encontrar el mejor orden de los nodos de 'remainder' que minimice:
  // cost = distance(prefix.back(), p[0]) + sum(distance(p[i], p[i+1])) + distance(p[last], 0)
  double best_cost = std::numeric_limits<double>::max();
  std::vector<int> best_subroute;

  // Ordenamos 'remainder' para usar next_permutation
  std::sort(remainder.begin(), remainder.end());
  do {
    auto current_time = std::chrono::steady_clock::now();
    if (std::chrono::duration_cast<std::chrono::milliseconds>(current_time - start_time).count() > time_limit_ms) {
      break; // Se excedió el tiempo límite
    }
    double current_cost = 0.0;
    // Costo desde el último nodo del prefijo hasta el primer nodo de la permutación.
    current_cost += graph.GetDistance(prefix.back(), remainder.front());
    // Costo entre nodos consecutivos de la permutación.
    for (size_t i = 0; i < remainder.size() - 1; i++) {
      current_cost += graph.GetDistance(remainder[i], remainder[i+1]);
    }
    // Costo desde el último nodo de la permutación hasta la ciudad de origen (0).
    current_cost += graph.GetDistance(remainder.back(), 0);

    if(current_cost < best_cost) {
      best_cost = current_cost;
      best_subroute = remainder;
    }
  } while(std::next_permutation(remainder.begin(), remainder.end()));

  // Combinamos el prefijo y el subproblema optimizado para formar la ruta completa.
  full_route = prefix;
  full_route.insert(full_route.end(), best_subroute.begin(), best_subroute.end());
  // Cerramos el ciclo volviendo a la ciudad de origen.
  full_route.push_back(0);

  auto end_time = std::chrono::steady_clock::now();
  long long duration_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time).count();
  return {full_route, duration_ms};
}
