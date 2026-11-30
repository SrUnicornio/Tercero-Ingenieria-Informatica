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
 * @file instructions_jumps.h
 * @brief Declara las instrucciones JUMP, JZERO, JGTZ y HALT para la máquina RAM.
 * 
 * Historial de revisiones:
 *   - 04/02/2025 - Creación del archivo.
 * 
 * @see i_instruction.h
 * 
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#ifndef INSTRUCTIONS_JUMPS_H_
#define INSTRUCTIONS_JUMPS_H_

#include "i_instruction.h"
#include <string>

/**
* @brief Instrucción JUMP: salta incondicionalmente a la etiqueta especificada.
*/
class InstructionJump : public IInstruction {
public:
  /**
  * @brief Constructor.
  * @param label Etiqueta destino.
  */
  explicit InstructionJump(const std::string &label) : label_(label) {}

  /**
  * @brief Ejecuta la instrucción JUMP.
  * @param machine Referencia a la máquina RAM.
  */
  void Execute(RamMachineSimulator &machine) override;

private:
  std::string label_;  ///< Etiqueta destino.
};

/**
* @brief Instrucción JZERO: salta a la etiqueta si el acumulador es 0.
*/
class InstructionJZero : public IInstruction {
public:
  /**
  * @brief Constructor.
  * @param label Etiqueta destino.
  */
  explicit InstructionJZero(const std::string &label) : label_(label) {}

  /**
  * @brief Ejecuta la instrucción JZERO.
  * @param machine Referencia a la máquina RAM.
  */
  void Execute(RamMachineSimulator &machine) override;

private:
  std::string label_;
};

/**
* @brief Instrucción JGTZ: salta a la etiqueta si el acumulador es mayor que 0.
*/
class InstructionJgtz : public IInstruction {
public:
  /**
  * @brief Constructor.
  * @param label Etiqueta destino.
  */
  explicit InstructionJgtz(const std::string &label) : label_(label) {}

  /**
  * @brief Ejecuta la instrucción JGTZ.
  * @param machine Referencia a la máquina RAM.
  */
  void Execute(RamMachineSimulator &machine) override;

private:
  std::string label_;
};

/**
* @brief Instrucción HALT: detiene la ejecución del programa.
*/
class InstructionHalt : public IInstruction {
public:
  /**
  * @brief Ejecuta la instrucción HALT, finalizando la ejecución.
  * @param machine Referencia a la máquina RAM.
  */
  void Execute(RamMachineSimulator &machine) override;
};

#endif  // INSTRUCTIONS_JUMPS_H_
