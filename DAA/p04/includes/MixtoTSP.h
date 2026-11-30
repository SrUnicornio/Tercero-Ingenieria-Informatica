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
 * @file MixtoTSP.h
 * @brief Implementa el algoritmo mixto para el TSP, combinando los métodos voraz y fuerza bruta.
 *
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#ifndef MIXTO_TSP_H
#define MIXTO_TSP_H

#include "TSPAlgorithm.h"
#include "Graph.h"
#include <vector>
#include <chrono>

/**
 * @file MixtoTSP.hpp
 * @brief Implementa el algoritmo mixto para el TSP.
 *
 * El algoritmo mixto combina el algoritmo voraz y el de fuerza bruta:
 * - Los primeros 75% nodos se determinan utilizando el algoritmo voraz.
 * - El restante 25% se determina mediante fuerza bruta.
 */
class MixtoTSP : public TSPAlgorithm {
 public:
  /**
   * @brief Resuelve el TSP combinando el algoritmo voraz y fuerza bruta.
   *
   * Se calcula primero la ruta voraz, se toma el prefijo (75% de los nodos) y se reordena el
   * subproblema restante mediante fuerza bruta, considerando como punto de partida el último nodo
   * del prefijo y cerrando la ruta al regresar a la ciudad de origen.
   *
   * @param graph El grafo que representa la instancia del TSP.
   * @param time_limit_ms Límite de tiempo en milisegundos para la ejecución.
   * @return Un par con la ruta resultante y el tiempo de ejecución en milisegundos.
   */
  std::pair<std::vector<int>, long long> Solve(const Graph &graph, long long time_limit_ms) override;
};

#endif  // MIXTO_TSP_H
