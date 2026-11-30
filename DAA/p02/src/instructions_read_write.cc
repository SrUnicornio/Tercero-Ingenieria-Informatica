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
 * @file instructions_read_write.cc
 * @brief Implementa las instrucciones READ y WRITE para la máquina RAM.
 * 
 * Historial de revisiones:
 *   - 04/02/2025 - Creación del archivo.
 * 
 * @see instructions_read_write.h
 * 
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#include "instructions_read_write.h"
#include "ram_machine_simulator.h"
#include <stdexcept>

/**
 * @brief Ejecuta la instrucción READ.
 * @param machine Máquina RAM sobre la que se ejecuta la instrucción.
 * @throws std::runtime_error Si se intenta usar R0 como operando.
 */
void InstructionRead::Execute(RamMachineSimulator &machine) {
  // Comprobación: no se permite usar R0 como operando en READ.
  if (operand_mode_->UsesRegisterZero()) {
    throw std::runtime_error("Error: No se permite usar R0 como operando en READ.");
  }
  long long input_value = machine.ReadFromInputTape();
  operand_mode_->SetValue(machine, input_value);
  machine.IncrementExecutedInstructionCount();
}

/**
 * @brief Ejecuta la instrucción WRITE.
 * @param machine Máquina RAM sobre la que se ejecuta la instrucción.
 * @throws std::runtime_error Si se intenta usar R0 como operando.
 */
void InstructionWrite::Execute(RamMachineSimulator &machine) {
  // Comprobación: no se permite usar R0 como operando en WRITE.
  if (operand_mode_->UsesRegisterZero()) {
    throw std::runtime_error("Error: No se permite usar R0 como operando en WRITE.");
  }
  long long value_to_write = operand_mode_->GetValue(machine);
  machine.WriteToOutputTape(value_to_write);
  machine.IncrementExecutedInstructionCount();
}
