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
 * @file instructions_jumps.cc
 * @brief Implementa las instrucciones JUMP, JZERO, JGTZ y HALT para la máquina RAM.
 * 
 * Historial de revisiones:
 *   - 04/02/2025 - Creación del archivo.
 * 
 * @see instructions_jumps.h
 * 
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#include "instructions_jumps.h"
#include "ram_machine_simulator.h"
#include <stdexcept>

/**
 * @brief Ejecuta la instrucción JUMP.
 * @param machine Máquina RAM sobre la que se ejecuta la instrucción.
 * @throws std::runtime_error Si la etiqueta no existe.
 */
void InstructionJump::Execute(RamMachineSimulator &machine) {
  if (!machine.HasLabel(label_)) {
    throw std::runtime_error("Etiqueta no encontrada: " + label_);
  }
  size_t jump_index = machine.GetInstructionIndexForLabel(label_);
  machine.SetProgramCounter(jump_index);
  machine.IncrementExecutedInstructionCount();
}

/**
 * @brief Ejecuta la instrucción JZERO.
 * @param machine Máquina RAM sobre la que se ejecuta la instrucción.
 * @throws std::runtime_error Si la etiqueta no existe.
 */
void InstructionJZero::Execute(RamMachineSimulator &machine) {
  if (machine.GetAccumulatorRegister() == 0) {
    if (!machine.HasLabel(label_)) {
      throw std::runtime_error("Etiqueta no encontrada: " + label_);
    }
    size_t jump_index = machine.GetInstructionIndexForLabel(label_);
    machine.SetProgramCounter(jump_index);
  }
  machine.IncrementExecutedInstructionCount();
}

/**
 * @brief Ejecuta la instrucción JGTZ.
 * @param machine Máquina RAM sobre la que se ejecuta la instrucción.
 * @throws std::runtime_error Si la etiqueta no existe.
 */
void InstructionJgtz::Execute(RamMachineSimulator &machine) {
  if (machine.GetAccumulatorRegister() > 0) {
    if (!machine.HasLabel(label_)) {
      throw std::runtime_error("Etiqueta no encontrada: " + label_);
    }
    size_t jump_index = machine.GetInstructionIndexForLabel(label_);
    machine.SetProgramCounter(jump_index);
  }
  machine.IncrementExecutedInstructionCount();
}

/**
 * @brief Ejecuta la instrucción HALT.
 * @param machine Máquina RAM sobre la que se ejecuta la instrucción.
 */
void InstructionHalt::Execute(RamMachineSimulator &machine) {
  machine.SetProgramCounter(machine.GetProgramInstructionsCount());
  machine.IncrementExecutedInstructionCount();
}
