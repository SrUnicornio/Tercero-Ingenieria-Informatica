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
 * @file sorter.h
 * @brief Clase abstracta que implementa el patrón de diseño Strategy.
 *
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#ifndef SORTER_H
#define SORTER_H

#include <vector>
#include "mergeSort.h"
#include "quickSort.h"

/**
 * @brief Class that implements the Sorter pattern.
 * @tparam T Type of the elements in the vector.
 */
template <typename T>
class Sorter {
 public:
  virtual ~Sorter() = default;
  virtual std::vector<T> Sort(const std::vector<T>& data) = 0;
};

/**
 * @brief Class that implements the Merge Sort algorithm.
 * @tparam T Type of the elements in the vector.
 */
template <typename T>
class MergeSortSorter : public Sorter<T> {
 private:
  MergeSort<T> mergeSort;

 public:
  std::vector<T> Sort(const std::vector<T>& data) override {
    return mergeSort.Solve(data, data.size());
  }

  int GetMaxRecursionLevel() const { return mergeSort.GetMaxRecursionLevel(); }
  int GetTotalRecursiveCalls() const { return mergeSort.GetTotalRecursiveCalls(); }
};

/**
 * @brief Class that implements the Quick Sort algorithm.
 * @tparam T Type of the elements in the vector.
 */
template <typename T>
class QuickSortSorter : public Sorter<T> {
 private:
  QuickSort<T> quickSort;

 public:
  std::vector<T> Sort(const std::vector<T>& data) override {
    return quickSort.Solve(data, data.size());
  }

  int GetMaxRecursionLevel() const { return quickSort.GetMaxRecursionLevel(); }
  int GetTotalRecursiveCalls() const { return quickSort.GetTotalRecursiveCalls(); }
};

#endif  // SORTER_H