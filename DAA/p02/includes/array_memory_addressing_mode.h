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
 * @file array_memory_addressing_mode.h
 * @brief Declara la clase para el modo de direccionamiento de arrays en registros.
 * 
 * Por ejemplo, "LOAD 3[5]" carga en el acumulador el valor almacenado en R3, posición 5.
 * 
 * Historial de revisiones:
 *   - 04/02/2025 - Creación del archivo.
 * 
 * @see memory_addressing_mode.h
 * 
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#ifndef ARRAY_MEMORY_ADDRESSING_MODE_H_
#define ARRAY_MEMORY_ADDRESSING_MODE_H_

#include "memory_addressing_mode.h"

/**
* @brief Modo de direccionamiento de arrays.
*/
class ArrayMemoryAddressingMode : public IMemoryAddressingMode {
public:
  /**
  * @brief Constructor.
  * @param reg_idx Índice del registro base.
  * @param pos Posición del array dentro del registro.
  */
  ArrayMemoryAddressingMode(int reg_idx, int pos)
      : register_index_(reg_idx), pointer_position_reg_(pos) {}

  /**
  * @brief Obtiene el valor almacenado en la celda especificada.
  * @param machine Referencia a la máquina RAM.
  * @return Valor almacenado en R[register_index_][array_position_].
  */
  long long GetValue(RamMachineSimulator &machine) const override;

  /**
  * @brief Escribe un valor en la celda especificada.
  * @param machine Referencia a la máquina RAM.
  * @param new_value Valor a escribir.
  */
  void SetValue(RamMachineSimulator &machine, long long new_value) override;

  /**
   * @brief Determina si se está utilizando el registro 0.
   * @return true si register_index_ es 0, false en caso contrario.
   */
  bool UsesRegisterZero() const override { return (register_index_ == 0); }

private:
  int register_index_;   ///< Índice del registro base.
  int pointer_position_reg_;   ///< Posición del array dentro del registro dado por un registro.
};

#endif  // ARRAY_MEMORY_ADDRESSING_MODE_H_
