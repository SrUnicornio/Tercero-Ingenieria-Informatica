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
 * @file instructions_read_write.h
 * @brief Declara las instrucciones READ y WRITE para la máquina RAM.
 * 
 * Historial de revisiones:
 *   - 04/02/2025 - Creación del archivo.
 * 
 * @see i_instruction.h
 * 
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#ifndef INSTRUCTIONS_READ_WRITE_H_
#define INSTRUCTIONS_READ_WRITE_H_

#include "i_instruction.h"
#include <memory>
#include "memory_addressing_mode.h"

/**
* @brief Instrucción READ: lee un valor de la cinta de entrada y lo almacena en el operando.
*/
class InstructionRead : public IInstruction {
public:
  /**
  * @brief Constructor.
  * @param mode Objeto que implementa el modo de direccionamiento.
  */
  explicit InstructionRead(std::unique_ptr<IMemoryAddressingMode> mode)
      : operand_mode_(std::move(mode)) {}

  /**
  * @brief Ejecuta la instrucción READ.
  * @param machine Referencia a la máquina RAM.
  */
  void Execute(RamMachineSimulator &machine) override;

private:
  std::unique_ptr<IMemoryAddressingMode> operand_mode_;
};

/**
* @brief Instrucción WRITE: obtiene un valor del operando y lo escribe en la cinta de salida.
*/
class InstructionWrite : public IInstruction {
public:
  /**
  * @brief Constructor.
  * @param mode Objeto que implementa el modo de direccionamiento.
  */
  explicit InstructionWrite(std::unique_ptr<IMemoryAddressingMode> mode)
      : operand_mode_(std::move(mode)) {}

  /**
  * @brief Ejecuta la instrucción WRITE.
  * @param machine Referencia a la máquina RAM.
  */
  void Execute(RamMachineSimulator &machine) override;
  
private:
  std::unique_ptr<IMemoryAddressingMode> operand_mode_;
};

#endif  // INSTRUCTIONS_READ_WRITE_H_
