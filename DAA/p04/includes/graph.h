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
 * @file graph.h
 * @brief Clase que representa el grafo completo del problema TSP.
 *
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <vector>
#include <unordered_map>

/**
 * @brief Representa el grafo completo del problema TSP.
 *
 * La clase Graph almacena la matriz de distancias entre ciudades, la lista de nombres
 * y el mapeo de nombre a índice. Proporciona métodos para cargar una instancia desde un fichero
 * y para consultar las distancias y nombres.
 */
class Graph {
 public:
  /**
   * @brief Constructor por defecto.
   */
  Graph();

  /**
   * @brief Carga una instancia del problema TSP desde un fichero.
   *
   * El fichero debe tener el siguiente formato:
   * <pre>
   * num_ciudades
   * ciudad1 ciudad2 distancia
   * ...
   * </pre>
   *
   * @param filename Ruta al fichero de instancia.
   * @return true si se carga correctamente; false en caso contrario.
   */
  bool LoadFromFile(const std::string &filename);

  /**
   * @brief Obtiene la distancia entre dos ciudades indicadas por sus índices.
   *
   * @param i Índice de la primera ciudad.
   * @param j Índice de la segunda ciudad.
   * @return La distancia entre ciudad i y ciudad j.
   */
  double GetDistance(int i, int j) const;

  /**
   * @brief Retorna el número de ciudades del grafo.
   *
   * @return Número de ciudades.
   */
  int GetNumCities() const;

  /**
   * @brief Retorna el nombre de una ciudad dado su índice.
   *
   * @param index Índice de la ciudad.
   * @return Nombre de la ciudad.
   */
  std::string GetCityName(int index) const;

 private:
  int num_cities_;
  std::vector<std::vector<double>> distance_matrix_;
  std::vector<std::string> city_names_;
  std::unordered_map<std::string, int> city_indices_;
};

#endif  // GRAPH_H
