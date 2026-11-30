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
 * @date 04/03/2025
 *
 * @file binarySearch.h
 * @brief Clase que implementa el algoritmo de búsqueda binaria.
 * 
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#ifndef BINARYSEARCH_H
#define BINARYSEARCH_H

#include <vector>

#include "framework.h"

/**
 * @brief Class that implements the Binary Search algorithm.
 * @tparam T Type of the elements in the vector.
 */
template <typename T>
class BinarySearch : public Framework<std::vector<T>, int> {
 public:
  BinarySearch(T target) : target_(target) {}

  bool Small(const std::vector<T>& p) const override { return p.size() <= 1; }

  int SolveSmall(const std::vector<T>& p) const override {
    if (!p.empty() && p[0] == target_) {
      return 0;  // Return the index of the target
    }
    return -1;  // Target not found
  }

  std::vector<std::vector<T>> Divide(const std::vector<T>& p,
                                     int tamanio) const override {
    (void)tamanio;  // Evitar advertencias de "unused parameter"
    int mid = p.size() / 2;
    std::vector<T> left(p.begin(), p.begin() + mid);
    std::vector<T> right(p.begin() + mid, p.end());
    return {left, right};
  }

  int Combine(const int& s1, const int& s2) const override {
    if (s1 != -1) {
      return s1;  // Return the index of the target
    } else {
      return s2;  // Return the index of the target
    }
  }

  std::string Recurrence() const override { return "T(n) <= T(n/2) + O(1)"; }
  
 private:
  T target_;  // Element to search for
};

#endif  // BINARYSEARCH_H