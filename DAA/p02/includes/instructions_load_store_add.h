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
 * @file instructions_load_store_add.h
 * @brief Declara las instrucciones LOAD, STORE y ADD para la máquina RAM.
 * 
 * Historial de revisiones:
 *   - 04/02/2025 - Creación del archivo.
 * 
 * @see i_instruction.h
 * 
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#ifndef INSTRUCTIONS_LOAD_STORE_ADD_H_
#define INSTRUCTIONS_LOAD_STORE_ADD_H_

#include "i_instruction.h"
#include <memory>
#include "memory_addressing_mode.h"

/**
* @brief Instrucción LOAD: asigna al acumulador el valor obtenido del operando.
*/
class InstructionLoad : public IInstruction {
public:
  /**
  * @brief Constructor.
  * @param mode Objeto que implementa el modo de direccionamiento.
  */
  explicit InstructionLoad(std::unique_ptr<IMemoryAddressingMode> mode)
      : operand_mode_(std::move(mode)) {}

  /**
  * @brief Ejecuta la instrucción LOAD.
  * @param machine Referencia a la máquina RAM.
  */
  void Execute(RamMachineSimulator &machine) override;

private:
  std::unique_ptr<IMemoryAddressingMode> operand_mode_;  ///< Modo de direccionamiento del operando.
};

/**
* @brief Instrucción STORE: almacena en el operando el valor del acumulador.
*/
class InstructionStore : public IInstruction {
public:
  /**
  * @brief Constructor.
  * @param mode Objeto que implementa el modo de direccionamiento.
  */
  explicit InstructionStore(std::unique_ptr<IMemoryAddressingMode> mode)
      : operand_mode_(std::move(mode)) {}

  /**
  * @brief Ejecuta la instrucción STORE.
  * @param machine Referencia a la máquina RAM.
  */
  void Execute(RamMachineSimulator &machine) override;

private:
  std::unique_ptr<IMemoryAddressingMode> operand_mode_;  ///< Modo de direccionamiento del operando.
};

/**
* @brief Instrucción ADD: suma al acumulador el valor obtenido del operando.
*/
class InstructionAdd : public IInstruction {
public:
  /**
  * @brief Constructor.
  * @param mode Objeto que implementa el modo de direccionamiento.
  */
  explicit InstructionAdd(std::unique_ptr<IMemoryAddressingMode> mode)
      : operand_mode_(std::move(mode)) {}

  /**
  * @brief Ejecuta la instrucción ADD.
  * @param machine Referencia a la máquina RAM.
  */
  void Execute(RamMachineSimulator &machine) override;

private:
  std::unique_ptr<IMemoryAddressingMode> operand_mode_;  ///< Modo de direccionamiento del operando.
};

#endif  // INSTRUCTIONS_LOAD_STORE_ADD_H_
 