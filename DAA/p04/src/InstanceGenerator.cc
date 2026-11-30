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
 * @file InstanceGenerator.cc
 * @brief Implementación de la generación de instancias aleatorias para el TSP.
 *
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#include "InstanceGenerator.h"
#include <fstream>
#include <random>
#include <string>
#include <vector>
#include <iostream>

bool InstanceGenerator::GenerateInstance(int num_cities, const std::string &output_filename) {
  std::ofstream outfile(output_filename);
  if (!outfile.is_open()) {
    std::cerr << "✘ [ERROR] No se pudo abrir el fichero " << output_filename << std::endl;
    return false;
  }
  outfile << num_cities << std::endl;
  // Genera nombres de ciudades: de la 'A' a la 'Z' o "CityX" si son más de 26.
  std::vector<std::string> city_names;
  for (int i = 0; i < num_cities; ++i) {
    if (i < 26) {
      city_names.push_back(std::string(1, 'A' + i));
    } else {
      city_names.push_back("City" + std::to_string(i));
    }
  }
  
  // Genera distancias aleatorias entre 5 y 100.
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<> dis(5, 100);
  
  // Escribe la distancia para cada par (únicamente una vez por par)
  for (int i = 0; i < num_cities; ++i) {
    for (int j = i + 1; j < num_cities; ++j) {
      double distance = dis(gen);
      outfile << city_names[i] << " " << city_names[j] << " " << distance << std::endl;
    }
  }
  outfile.close();
  return true;
}
 