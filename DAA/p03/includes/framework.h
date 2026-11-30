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
 * @file framework.h
 * @brief Clase abstracta que implementa el patrón de diseño Divide y Vencerás.
 *
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#ifndef FRAMEWORK_H
#define FRAMEWORK_H

#include <chrono>
#include <string>
#include <vector>

/**
 * @brief Abstract class that implements the Divide and Conquer pattern.
 * @tparam Problema Type of the problem to be solved.
 * @tparam Solucion Type of the solution to the problem.
 */
template <typename Problema, typename Solucion>
class Framework {
 public:
  Framework() : max_recursion_level_(0), total_recursive_calls_(0) {}

  virtual ~Framework() = default;

  /**
   * @brief Check if the problem is small enough to be solved directly.
   * @param p Problem to be solved.
   * @return True if the problem is small enough, false otherwise.
   */
  virtual bool Small(const Problema& p) const = 0;

  /**
   * @brief Solve the problem directly.
   * @param p Problem to be solved.
   * @return Solution to the problem.
   */
  virtual Solucion SolveSmall(const Problema& p) const = 0;

  /**
   * @brief Divide the problem into subproblems.
   * @param p Problem to be divided.
   * @param tamanio Size of the problem.
   * @return Vector with the subproblems.
   */
  virtual std::vector<Problema> Divide(const Problema& p,
                                       int tamanio) const = 0;

  /**
   * @brief Combine the solutions of the subproblems.
   * @param s1 Solution of the first subproblem.
   * @param s2 Solution of the second subproblem.
   * @return Combined solution.
   */
  virtual Solucion Combine(const Solucion& s1, const Solucion& s2) const = 0;

  /**
   * @brief Solve the problem using Divide and Conquer.
   * @param p Problem to be solved.
   * @param tamanio Size of the problem.
   * @param current_level Current recursion level (default: 0).
   * @return Solution to the problem.
   */
  virtual Solucion Solve(const Problema& p, int tamanio,
                         int current_level = 0) {
    // Update max recursion level
    if (current_level > max_recursion_level_) {
      max_recursion_level_ = current_level;
    }

    // Increment total recursive calls
    total_recursive_calls_++;

    if (Small(p)) {
      return SolveSmall(p);
    } else {
      std::vector<Problema> subproblemas = Divide(p, tamanio);
      Solucion s1 = Solve(subproblemas[0], tamanio / 2, current_level + 1);
      Solucion s2 = Solve(subproblemas[1], tamanio / 2, current_level + 1);
      return Combine(s1, s2);
    }
  }

  /**
   * @brief Get the recurrence relation of the algorithm.
   * @return Recurrence relation as a string.
   */
  virtual std::string Recurrence() const = 0;

  /**
   * @brief Get the maximum recursion level reached.
   * @return Maximum recursion level.
   */
  int GetMaxRecursionLevel() const { return max_recursion_level_; }

  /**
   * @brief Get the total number of recursive calls.
   * @return Total number of recursive calls.
   */
  int GetTotalRecursiveCalls() const { return total_recursive_calls_; }

 protected:                    // Cambiar de private a protected
  int max_recursion_level_;    // Maximum recursion level reached
  int total_recursive_calls_;  // Total number of recursive calls
};

#endif  // FRAMEWORK_H