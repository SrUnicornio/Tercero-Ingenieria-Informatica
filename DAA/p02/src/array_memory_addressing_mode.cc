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
 * @file array_memory_addressing_mode.cc
 * @brief Implementa el modo de direccionamiento de arrays.
 * 
 * Historial de revisiones:
 *   - 04/02/2025 - Creación del archivo.
 * 
 * @see array_memory_addressing_mode.h
 * 
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#include "array_memory_addressing_mode.h"
#include "ram_machine_simulator.h"

/**
 * @brief Obtiene el valor de la dirección de un array.
 * @param machine Referencia a la máquina RAM.
 * @return Valor almacenado en la posición del array indicada.
 */
long long ArrayMemoryAddressingMode::GetValue(RamMachineSimulator &machine) const {
  auto array_position = machine.GetRegisterValue(pointer_position_reg_);
  return machine.GetRegisterCellValue(register_index_, array_position);
}

/**
 * @brief Escribe un valor en la dirección de un array.
 * @param machine Referencia a la máquina RAM.
 * @param new_value Valor a escribir.
 */
void ArrayMemoryAddressingMode::SetValue(RamMachineSimulator &machine, long long new_value) {
  auto array_position = machine.GetRegisterValue(pointer_position_reg_);
  machine.SetRegisterCellValue(register_index_, array_position, new_value);
}
