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
 * @file instructions_load_store_add.cc
 * @brief Implementa las instrucciones LOAD, STORE y ADD para la máquina RAM.
 * 
 * Historial de revisiones:
 *   - 04/02/2025 - Creación del archivo.
 * 
 * @see instructions_load_store_add.h
 * 
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#include "instructions_load_store_add.h"
#include "ram_machine_simulator.h"
#include <stdexcept>

/**
 * @brief Ejecuta la instrucción LOAD.
 * @param machine Máquina RAM sobre la que se ejecuta la instrucción.
 */
void InstructionLoad::Execute(RamMachineSimulator &machine) {
  long long value = operand_mode_->GetValue(machine);
  machine.SetAccumulatorRegister(value);
  machine.IncrementExecutedInstructionCount();
}

/**
 * @brief Ejecuta la instrucción STORE.
 * @param machine Máquina RAM sobre la que se ejecuta la instrucción.
 */
void InstructionStore::Execute(RamMachineSimulator &machine) {
  long long accumulator_value = machine.GetAccumulatorRegister();
  operand_mode_->SetValue(machine, accumulator_value);
  machine.IncrementExecutedInstructionCount();
}

/**
 * @brief Ejecuta la instrucción ADD.
 * @param machine Máquina RAM sobre la que se ejecuta la instrucción.
 */
void InstructionAdd::Execute(RamMachineSimulator &machine) {
  long long operand_value = operand_mode_->GetValue(machine);
  long long current_accumulator = machine.GetAccumulatorRegister();
  machine.SetAccumulatorRegister(current_accumulator + operand_value);
  machine.IncrementExecutedInstructionCount();
}
