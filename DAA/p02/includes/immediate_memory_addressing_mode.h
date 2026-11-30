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
 * @file immediate_memory_addressing_mode.h
 * @brief Declara la clase para el modo de direccionamiento inmediato (constante).
 * 
 * En este modo, por ejemplo, "LOAD =10" carga el valor 10 directamente en el acumulador.
 * No permite escritura.
 * 
 * Historial de revisiones:
 *   - 04/02/2025 - Creación del archivo.
 * 
 * @see memory_addressing_mode.h
 * 
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#ifndef IMMEDIATE_MEMORY_ADDRESSING_MODE_H_
#define IMMEDIATE_MEMORY_ADDRESSING_MODE_H_

#include "memory_addressing_mode.h"

/**
* @brief Modo de direccionamiento inmediato (constante).
*/
class ImmediateMemoryAddressingMode : public IMemoryAddressingMode {
public:
  /**
  * @brief Constructor.
  * @param val Valor inmediato.
  */
  explicit ImmediateMemoryAddressingMode(long long val) : immediate_value_(val) {}

  /**
  * @brief Devuelve el valor inmediato.
  * @param machine Referencia a la máquina RAM (no se utiliza).
  * @return El valor inmediato.
  */
  long long GetValue(RamMachineSimulator &machine) const override;

  /**
  * @brief No permite modificar el valor inmediato.
  * @param machine Referencia a la máquina RAM.
  * @param new_value Valor a escribir (sin efecto).
  */
  void SetValue(RamMachineSimulator &machine, long long new_value) override;

  /**
   * @brief Devuelve false ya que un operando inmediato no utiliza registro.
   */
  bool UsesRegisterZero() const override { return false; }

private:
  long long immediate_value_;  ///< Valor inmediato.
};

#endif  // IMMEDIATE_MEMORY_ADDRESSING_MODE_H_
