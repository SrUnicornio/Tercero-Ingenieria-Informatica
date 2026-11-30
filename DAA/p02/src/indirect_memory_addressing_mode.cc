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
 * @file indirect_memory_addressing_mode.cc
 * @brief Implementa el modo de direccionamiento indirecto.
 * 
 * Historial de revisiones:
 *   - 04/02/2025 - Creación del archivo.
 * 
 * @see indirect_memory_addressing_mode.h
 * 
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#include "indirect_memory_addressing_mode.h"
#include "ram_machine_simulator.h"
/**
 * @brief Obtiene el valor de la dirección indirecta.
 * @param machine Referencia a la máquina RAM.
 * @return Valor almacenado en la posición indicada por el registro.
 */
long long IndirectMemoryAddressingMode::GetValue(RamMachineSimulator &machine) const {
  long long real_register_index = machine.GetRegisterCellValue(register_index_, 0);
  if (real_register_index == 0) {
    return machine.GetAccumulatorRegister();
  } else {
    return machine.GetRegisterCellValue(real_register_index, 0);
  }
}

/**
 * @brief Escribe un valor en la dirección indirecta.
 * @param machine Referencia a la máquina RAM.
 * @param new_value Valor a escribir.
 */
void IndirectMemoryAddressingMode::SetValue(RamMachineSimulator &machine, long long new_value) {
  long long real_register_index = machine.GetRegisterCellValue(register_index_, 0);
  // std::cout << "Real register index: " << real_register_index << std::endl;
  if (real_register_index == 0) {
    machine.SetAccumulatorRegister(new_value);
  } else {
    machine.SetRegisterCellValue(real_register_index, 0, new_value);
  }
}
