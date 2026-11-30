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
 * @file indirect_memory_addressing_mode.h
 * @brief Declara la clase para el modo de direccionamiento indirecto.
 * 
 * En este modo, por ejemplo, "LOAD *5" carga en el acumulador el valor almacenado en R[R5[0]].
 * 
 * Historial de revisiones:
 *   - 04/02/2025 - Creación del archivo.
 * 
 * @see memory_addressing_mode.h
 * 
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#ifndef INDIRECT_MEMORY_ADDRESSING_MODE_H_
#define INDIRECT_MEMORY_ADDRESSING_MODE_H_

#include "memory_addressing_mode.h"

/**
* @brief Modo de direccionamiento indirecto.
*/
class IndirectMemoryAddressingMode : public IMemoryAddressingMode {
public:
  /**
  * @brief Constructor.
  * @param register_index Índice base para el direccionamiento indirecto (ejemplo: 5 en "*5").
  */
  explicit IndirectMemoryAddressingMode(int register_index)
      : register_index_(register_index) {}

  /**
  * @brief Obtiene el valor mediante direccionamiento indirecto.
  * @param machine Referencia a la máquina RAM.
  * @return Valor obtenido de la dirección indirecta.
  */
  long long GetValue(RamMachineSimulator &machine) const override;

  /**
  * @brief Escribe un valor mediante direccionamiento indirecto.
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
  int register_index_;  ///< Índice base.
};

#endif  // INDIRECT_MEMORY_ADDRESSING_MODE_H_
 