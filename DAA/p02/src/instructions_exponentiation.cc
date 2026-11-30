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
 * @file instructions_exponentiation.cpp
 * @brief Implementa la instrucción EXP para la máquina RAM.
 *
 * La instrucción EXP eleva el valor del acumulador (R0) a la potencia del valor
 * obtenido del operando.
 *
 * Historial de revisiones:
 *   - 04/02/2025 - Creación del archivo.
 * 
 * @see instructions_exponentiation.h
 * 
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#include "instructions_exponentiation.h"
#include "ram_machine_simulator.h"
#include <stdexcept>

void InstructionExp::Execute(RamMachineSimulator &machine) {
  long long base = machine.GetAccumulatorRegister();
  long long exponent = operand_mode_->GetValue(machine);
  if (exponent < 0) {
    throw std::runtime_error("EXP: exponente negativo no soportado.");
  }
  long long result = 1;
  for (int i = 0; i < exponent; i++) {
    result *= base;
  }
  machine.SetAccumulatorRegister(result);
  machine.IncrementExecutedInstructionCount();
}
 