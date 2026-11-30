/** 
 * Universidad de La Laguna  
 * Escuela Superior de Ingeniería y Tecnología  
 * Grado en Ingeniería Informática  
 * Asignatura: Diseño y Análisis de Algoritmos  
 * Curso: 3º  
 * Práctica 2: Experimentación y complejidad computacional  
 * 
 * @authors
 *   Gerard Antony Caramazza Vilá <alu0101229775@ull.edu.es>
 *   Álvaro Pérez Ramos <alu0101574042@ull.edu.es>
 * 
 * @date 04/02/2025
 * 
 * @file memory_addressing_mode.h
 * @brief Declara la interfaz base para los modos de direccionamiento de la RAM.
 * 
 * @see https://campusingenieriaytecnologia2425.ull.es/mod/assign/view.php?id=24914
 * @see https://docs.google.com/document/d/1SZ7f28AwgvjGsbu18-xMvcn0CzK1aOUGNpXCLbBrbGU/edit
 * 
 * Historial de revisiones:
 *   - 04/02/2025 - Creación del archivo.
 * 
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#ifndef MEMORY_ADDRESSING_MODE_H_
#define MEMORY_ADDRESSING_MODE_H_

#include <stdexcept>
#include <string>

class RamMachineSimulator;  ///< Declaración adelantada para evitar dependencias circulares

/**
* @brief Interfaz (Strategy) para los distintos modos de direccionamiento de la RAM.
*/
class IMemoryAddressingMode {
public:
  /// Destructor virtual.
  virtual ~IMemoryAddressingMode() = default;

  /**
  * @brief Obtiene el valor asociado al modo de direccionamiento.
  * @param machine Referencia a la instancia de RamMachineSimulator.
  * @return Valor obtenido de la memoria.
  */
  virtual long long GetValue(RamMachineSimulator &machine) const = 0;

  /**
  * @brief Almacena un nuevo valor en la posición indicada por el modo de direccionamiento.
  * @param machine Referencia a la instancia de RamMachineSimulator.
  * @param new_value Valor a escribir.
  */
  virtual void SetValue(RamMachineSimulator &machine, long long new_value) = 0;

  /**
   * @brief Determina si el modo de direccionamiento utiliza el registro 0.
   * @return true si utiliza R0, false en caso contrario.
   */
  virtual bool UsesRegisterZero() const = 0;
};

#endif  // MEMORY_ADDRESSING_MODE_H_
