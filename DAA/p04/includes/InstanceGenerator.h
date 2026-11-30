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
 * @file InstanceGenerator.hpp
 * @brief Genera instancias aleatorias para el problema TSP.
 *
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#ifndef INSTANCE_GENERATOR_H
#define INSTANCE_GENERATOR_H

#include <string>

/**
* @brief Genera ficheros de instancia para el TSP.
*
* La clase InstanceGenerator crea ficheros de instancia con un número especificado de nodos.
*/
class InstanceGenerator {
public:
  /**
  * @brief Genera una instancia TSP y la escribe en un fichero.
  *
  * El formato del fichero es:
  * <pre>
  * num_ciudades
  * ciudad1 ciudad2 distancia
  * ...
  * </pre>
  *
  * @param num_cities Número de ciudades a generar.
  * @param output_filename Ruta del fichero donde se guardará la instancia.
  * @return true si se genera y guarda correctamente; false en caso contrario.
  */
  bool GenerateInstance(int num_cities, const std::string &output_filename);
};

#endif  // INSTANCE_GENERATOR_H
 