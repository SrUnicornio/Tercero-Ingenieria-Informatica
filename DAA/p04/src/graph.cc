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
 * @file graph.cc
 * @brief Implementación de la clase Graph para el problema TSP.
 *
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#include "graph.h"
#include <fstream>
#include <sstream>
#include <iostream>

Graph::Graph() : num_cities_(0) {}

bool Graph::LoadFromFile(const std::string &filename) {
  std::ifstream infile(filename);
  if (!infile.is_open()) {
    std::cerr << "✘ [ERROR] No se pudo abrir el fichero " << filename << std::endl;
    return false;
  }

  infile >> num_cities_;
  distance_matrix_.resize(num_cities_, std::vector<double>(num_cities_, 0.0));
  city_names_.resize(num_cities_);

  int current_index = 0;
  std::string city1, city2;
  double distance;
  while (infile >> city1 >> city2 >> distance) {
    if (city_indices_.find(city1) == city_indices_.end()) {
      if (current_index < num_cities_) {
        city_indices_[city1] = current_index;
        city_names_[current_index] = city1;
        current_index++;
      }
    }
    if (city_indices_.find(city2) == city_indices_.end()) {
      if (current_index < num_cities_) {
        city_indices_[city2] = current_index;
        city_names_[current_index] = city2;
        current_index++;
      }
    }
    int index1 = city_indices_[city1];
    int index2 = city_indices_[city2];
    distance_matrix_[index1][index2] = distance;
    distance_matrix_[index2][index1] = distance;
  }
  infile.close();
  return true;
}

double Graph::GetDistance(int i, int j) const {
  if (i < 0 || i >= num_cities_ || j < 0 || j >= num_cities_) {
    return -1.0;
  }
  return distance_matrix_[i][j];
}

int Graph::GetNumCities() const {
  return num_cities_;
}

std::string Graph::GetCityName(int index) const {
  if (index < 0 || index >= num_cities_) {
    return "";
  }
  return city_names_[index];
}
