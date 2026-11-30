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
 * @file DirectMemoryAddressingMode.h
 * @brief Declara la clase para el modo de direccionamiento directo.
 * 
 * En este modo, por ejemplo, la instrucción "LOAD 5" carga en el acumulador el valor de R5 (posición 0).
 * 
 * Historial de revisiones:
 *   - 04/02/2025 - Creación del archivo.
 * 
 * @see MemoryAddressingMode.h
 * 
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#ifndef DIRECT_MEMORY_ADDRESSING_MODE_H_
#define DIRECT_MEMORY_ADDRESSING_MODE_H_

#include "memory_addressing_mode.h"

/**
* @brief Modo de direccionamiento directo.
*/
class DirectMemoryAddressingMode : public IMemoryAddressingMode {
public:
  /**
  * @brief Constructor.
  * @param register_index Índice del registro (ejemplo: 5 en "LOAD 5").
  */
  explicit DirectMemoryAddressingMode(int register_index)
      : register_index_(register_index) {}

  /**
  * @brief Obtiene el valor de la dirección directa.
  * @param machine Referencia a la máquina RAM.
  * @return Valor almacenado en el registro indicado.
  */
  long long GetValue(RamMachineSimulator &machine) const override;

  /**
  * @brief Escribe un valor en la dirección directa.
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
  int register_index_;  ///< Índice del registro a usar.
};

#endif  // DIRECT_MEMORY_ADDRESSING_MODE_H_
