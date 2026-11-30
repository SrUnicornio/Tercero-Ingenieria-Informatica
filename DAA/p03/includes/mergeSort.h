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
 * @file mergeSort.h
 * @brief Clase que implementa el algoritmo Merge Sort.
 *
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#ifndef MERGESORT_H
#define MERGESORT_H

#include <algorithm>
#include <vector>

#include "framework.h"

/**
 * @brief Class that implements the Merge Sort algorithm.
 * @tparam T Type of the elements in the vector.
 */
template <typename T>
class MergeSort : public Framework<std::vector<T>, std::vector<T>> {
 public:
  bool Small(const std::vector<T>& p) const override { return p.size() <= 1; }

  std::vector<T> SolveSmall(const std::vector<T>& p) const override {
    return p;
  }

  std::vector<std::vector<T>> Divide(const std::vector<T>& p,
                                     int tamanio) const override {
    (void)tamanio;  // Evitar advertencias de "unused parameter"
    int mid = p.size() / 2;
    std::vector<T> left(p.begin(), p.begin() + mid);
    std::vector<T> right(p.begin() + mid, p.end());
    return {left, right};
  }

  std::vector<T> Combine(const std::vector<T>& s1,
                         const std::vector<T>& s2) const override {
    std::vector<T> result;
    std::merge(s1.begin(), s1.end(), s2.begin(), s2.end(),
               std::back_inserter(result));
    return result;
  }

  std::string Recurrence() const override { return "T(n) <= 2T(n/2) + O(n)"; }
};

#endif  // MERGESORT_H