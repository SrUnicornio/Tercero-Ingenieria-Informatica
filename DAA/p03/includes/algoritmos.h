/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Diseño y Análisis de Algoritmos
 * Curso: 3º
 * Práctica 3: Divide y vencerás
 *
 * @authors
 *   Gerard Antony Caramazza Vilá <alu0101229775@ull.edu.es>
 *   Álvaro Pérez Ramos <alu0101574042@ull.edu.es>
 *
 * @date 04/02/2025
 *
 * @file algoritmos.h
 * @brief Clase abstracta que implementa el patrón de diseño Divide y Vencerás.
 *
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#ifndef ALGORITHM_H
#define ALGORITHM_H

#include <vector>

#include "binarySearch.h"
#include "hanoiTowers.h"

/**
 * @brief Class that implements the Algorithm pattern.
 * @tparam T Type of the elements in the vector.
 */
template <typename T>
class Algorithm {
 public:
  virtual ~Algorithm() = default;
  virtual std::vector<T> Execute(const std::vector<T>& data) = 0;
};

/**
 * @brief Class that implements the Binary Search algorithm.
 * @tparam T Type of the elements in the vector.
 */
template <typename T>
class BinarySearchAlgorithm : public Algorithm<T> {
 private:
  BinarySearch<T> binarySearch;
  T target_;

 public:
  BinarySearchAlgorithm(T target) : binarySearch(target), target_(target) {}

  std::vector<T> Execute(const std::vector<T>& data) override {
    int index = binarySearch.Solve(data, data.size());
    if (index != -1) {
      return {data[index]};  // Return the found element
    }
    return {};  // Return an empty vector if not found
  }
};

/**
 * @brief Class that implements the Hanoi Towers algorithm.
 * @tparam T Type of the elements in the vector.
 */
template <typename T>
class HanoiTowersAlgorithm : public Algorithm<T> {
 private:
  HanoiTowers hanoi;

 public:
  HanoiTowersAlgorithm(char origen, char destino, char auxiliar)
      : hanoi(origen, destino, auxiliar) {}

  std::vector<T> Execute(const std::vector<T>& data) override {
    return hanoi.Solve(data[0], data[0]);
  }
};

#endif  // ALGORITHM_H