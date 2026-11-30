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
 * @file direct_memory_addressing_mode.cc
 * @brief Implementa el modo de direccionamiento directo.
 * 
 * Historial de revisiones:
 *   - 04/02/2025 - Creación del archivo.
 * 
 * @see direct_memory_addressing_mode.h
 * 
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#include "direct_memory_addressing_mode.h"
#include "ram_machine_simulator.h"
#include <stdexcept>

/**
 * @brief Obtiene el valor de la dirección directa.
 * @param machine Referencia a la máquina RAM.
 * @return Valor almacenado en el registro indicado.
 */
long long DirectMemoryAddressingMode::GetValue(RamMachineSimulator &machine) const {
  if (register_index_ == 0) {
    return machine.GetAccumulatorRegister();
  } else {
    return machine.GetRegisterCellValue(register_index_, 0);
  }
}

/**
 * @brief Escribe un valor en la dirección directa.
 * @param machine Referencia a la máquina RAM.
 * @param new_value Valor a escribir.
 */
void DirectMemoryAddressingMode::SetValue(RamMachineSimulator &machine, long long new_value) {
  if (register_index_ == 0) {
    machine.SetAccumulatorRegister(new_value);
  } else {
    machine.SetRegisterCellValue(register_index_, 0, new_value);
  }
}
 