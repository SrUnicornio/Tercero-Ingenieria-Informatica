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
 * @file quickSort.h
 * @brief Clase que implementa el algoritmo Quick Sort.
 *
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#ifndef QUICKSORT_H
#define QUICKSORT_H

#include <vector>

#include "framework.h"

template <typename T>
class QuickSort : public Framework<std::vector<T>, std::vector<T>> {
 public:
  QuickSort() : max_recursion_level_(0), total_recursive_calls_(0) {}

  bool Small(const std::vector<T>& p) const override { return p.size() <= 1; }

  std::vector<T> SolveSmall(const std::vector<T>& p) const override {
    return p;
  }

  std::vector<std::vector<T>> Divide(const std::vector<T>& p,
                                     int tamanio) const override {
    (void)tamanio;  // Evitar advertencias de "unused parameter"
    if (p.empty()) return {{}, {}};

    int pivot = p[p.size() / 2];
    std::vector<T> left, right;

    for (size_t i = 0; i < p.size(); i++) {
      if (i != p.size() / 2) {
        if (p[i] < pivot)
          left.push_back(p[i]);
        else
          right.push_back(p[i]);
      }
    }

    return {left, right, {pivot}};
  }

  std::vector<T> Combine(const std::vector<T>& s1,
                         const std::vector<T>& s2) const override {
    std::vector<T> result = s1;
    result.insert(result.end(), s2.begin(), s2.end());
    return result;
  }

  std::vector<T> Solve(const std::vector<T>& p, int tamanio,
                       int current_level = 0) override {
    (void)tamanio;  // Evitar advertencias de "unused parameter"

    // Actualizar nivel máximo de recursión
    if (current_level > max_recursion_level_) {
      max_recursion_level_ = current_level;
    }

    // Actualizar total de llamadas recursivas
    total_recursive_calls_++;

    if (Small(p)) {
      return SolveSmall(p);
    } else {
      std::vector<std::vector<T>> subproblemas = Divide(p, tamanio);
      std::vector<T> s1 =
          Solve(subproblemas[0], tamanio / 2, current_level + 1);
      std::vector<T> s2 =
          Solve(subproblemas[1], tamanio / 2, current_level + 1);
      s1.push_back(subproblemas[2][0]);  // Agregar el pivote
      return Combine(s1, s2);
    }
  }

  std::string Recurrence() const override {
    return "T(n) <= T(n/2) + T(n/2) + O(n)";
  }

  int GetMaxRecursionLevel() const { return max_recursion_level_; }
  int GetTotalRecursiveCalls() const { return total_recursive_calls_; }

  private:
    int max_recursion_level_;    // Nivel máximo de recursión alcanzado
    int total_recursive_calls_;  // Total de llamadas recursivas
};

#endif  // QUICKSORT_H
