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
 * @file instructions_exponentiation.h
 * @brief Declara la instrucción EXP para la máquina RAM.
 *
 * La instrucción EXP eleva el valor del acumulador (R0) a la potencia del valor obtenido
 * del operando. Por ejemplo, si R0 = 2 y el operando es 3, se calculará 2^3 = 8.
 *
 * Historial de revisiones:
 *   - 18/02/2025 - Creación del archivo.
 * 
 * @see i_instruction.h
 * 
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#ifndef INSTRUCTIONS_EXPONENTIATION_H_
#define INSTRUCTIONS_EXPONENTIATION_H_

#include "i_instruction.h"
#include <memory>
#include "memory_addressing_mode.h"

/// Instrucción EXP: eleva el acumulador al valor del operando.
class InstructionExp : public IInstruction {
public:
  /**
  * @brief Constructor.
  * @param mode Puntero único al objeto que implementa el modo de direccionamiento del exponente.
  */
  explicit InstructionExp(std::unique_ptr<IMemoryAddressingMode> mode)
      : operand_mode_(std::move(mode)) {}

  /**
  * @brief Ejecuta la instrucción EXP.
  *
  * Calcula R0 = (R0)^(valor obtenido del operando). Si el exponente es negativo,
  * se lanza una excepción.
  *
  * @param machine Referencia a la máquina RAM.
  * @throws std::runtime_error Si el exponente es negativo.
  */
  void Execute(RamMachineSimulator &machine) override;

private:
  std::unique_ptr<IMemoryAddressingMode> operand_mode_;
};

#endif  // INSTRUCTIONS_EXPONENTIATION_H_
 