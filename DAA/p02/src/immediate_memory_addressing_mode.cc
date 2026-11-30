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
 * @file immediate_memory_addressing_mode.cc
 * @brief Implementa el modo de direccionamiento inmediato (constante).
 * 
 * Historial de revisiones:
 *   - 04/02/2025 - Creación del archivo.
 * 
 * @see immediate_memory_addressing_mode.h
 * 
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#include "immediate_memory_addressing_mode.h"
#include "ram_machine_simulator.h"

/**
 * @brief Obtiene el valor inmediato.
 * @param machine Referencia a la máquina RAM.
 * @return Valor inmediato.
 */
long long ImmediateMemoryAddressingMode::GetValue(RamMachineSimulator & /*machine*/) const {
  return immediate_value_;
}

/**
 * @brief No permite modificar el valor inmediato.
 * @param machine Referencia a la máquina RAM.
 * @param new_value Valor a escribir (sin efecto).
 * @throws std::runtime_error Si se intenta modificar un operando inmediato.
 */
void ImmediateMemoryAddressingMode::SetValue(RamMachineSimulator & /*machine*/, long long /*new_value*/) {
  throw std::runtime_error("Error: No se puede modificar un operando inmediato.");
}
