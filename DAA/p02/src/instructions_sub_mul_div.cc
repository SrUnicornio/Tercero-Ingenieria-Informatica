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
 * @file instructions_sub_mul_div.cc
 * @brief Implementa las instrucciones SUB, MUL y DIV para la máquina RAM.
 * 
 * Historial de revisiones:
 *   - 04/02/2025 - Creación del archivo.
 * 
 * @see instructions_sub_mul_div.h
 * 
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#include "instructions_sub_mul_div.h"
#include "ram_machine_simulator.h"
#include <stdexcept>

/**
 * @brief Ejecuta la instrucción SUB.
 * @param machine Máquina RAM sobre la que se ejecuta la instrucción.
 * @throws std::runtime_error Si se intenta modificar un operando inmediato.
 */
void InstructionSub::Execute(RamMachineSimulator &machine) {
  long long operand_value = operand_mode_->GetValue(machine);
  long long current_accumulator = machine.GetAccumulatorRegister();
  machine.SetAccumulatorRegister(current_accumulator - operand_value);
  machine.IncrementExecutedInstructionCount();
}

/**
 * @brief Ejecuta la instrucción MUL.
 * @param machine Máquina RAM sobre la que se ejecuta la instrucción.
 * @throws std::runtime_error Si se intenta dividir por 0.
 */
void InstructionMul::Execute(RamMachineSimulator &machine) {
  long long operand_value = operand_mode_->GetValue(machine);
  long long current_accumulator = machine.GetAccumulatorRegister();
  machine.SetAccumulatorRegister(current_accumulator * operand_value);
  machine.IncrementExecutedInstructionCount();
}

/**
 * @brief Ejecuta la instrucción DIV.
 * @param machine Máquina RAM sobre la que se ejecuta la instrucción.
 * @throws std::runtime_error Si se intenta dividir por 0.
 */
void InstructionDiv::Execute(RamMachineSimulator &machine) {
  long long operand_value = operand_mode_->GetValue(machine);
  if (operand_value == 0) {
    throw std::runtime_error("Error: División entre 0 en la instrucción DIV.");
  }
  long long current_accumulator = machine.GetAccumulatorRegister();
  machine.SetAccumulatorRegister(current_accumulator / operand_value);
  machine.IncrementExecutedInstructionCount();
}
