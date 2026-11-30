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
 * @file instructions_sub_mul_div.h
 * @brief Declara las instrucciones SUB, MUL y DIV para la máquina RAM.
 * 
 * Historial de revisiones:
 *   - 04/02/2025 - Creación del archivo.
 * 
 * @see i_instruction.h
 * 
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#ifndef INSTRUCTIONS_SUB_MUL_DIV_H_
#define INSTRUCTIONS_SUB_MUL_DIV_H_

#include "i_instruction.h"
#include <memory>
#include "memory_addressing_mode.h"

/**
* @brief Instrucción SUB: resta al acumulador el valor obtenido del operando.
*/
class InstructionSub : public IInstruction {
public:
  /**
  * @brief Constructor.
  * @param mode Objeto que implementa el modo de direccionamiento.
  */
  explicit InstructionSub(std::unique_ptr<IMemoryAddressingMode> mode)
      : operand_mode_(std::move(mode)) {}

  /**
  * @brief Ejecuta la instrucción SUB.
  * @param machine Referencia a la máquina RAM.
  */
  void Execute(RamMachineSimulator &machine) override;

private:
  std::unique_ptr<IMemoryAddressingMode> operand_mode_;
};

/**
* @brief Instrucción MUL: multiplica el acumulador por el valor obtenido del operando.
*/
class InstructionMul : public IInstruction {
public:
  /**
  * @brief Constructor.
  * @param mode Objeto que implementa el modo de direccionamiento.
  */
  explicit InstructionMul(std::unique_ptr<IMemoryAddressingMode> mode)
      : operand_mode_(std::move(mode)) {}

  /**
  * @brief Ejecuta la instrucción MUL.
  * @param machine Referencia a la máquina RAM.
  */
  void Execute(RamMachineSimulator &machine) override;

private:
  std::unique_ptr<IMemoryAddressingMode> operand_mode_;
};

/**
* @brief Instrucción DIV: divide el acumulador por el valor obtenido del operando.
*/
class InstructionDiv : public IInstruction {
public:
  /**
  * @brief Constructor.
  * @param mode Objeto que implementa el modo de direccionamiento.
  */
  explicit InstructionDiv(std::unique_ptr<IMemoryAddressingMode> mode)
      : operand_mode_(std::move(mode)) {}

  /**
  * @brief Ejecuta la instrucción DIV.
  * @param machine Referencia a la máquina RAM.
  * @throws std::runtime_error Si se intenta dividir entre 0.
  */
  void Execute(RamMachineSimulator &machine) override;

private:
  std::unique_ptr<IMemoryAddressingMode> operand_mode_;
};

#endif  // INSTRUCTIONS_SUB_MUL_DIV_H_
 