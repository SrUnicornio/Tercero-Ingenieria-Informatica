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
 * @file i_instruction.h
 * @brief Declara la interfaz base para todas las instrucciones de la máquina RAM.
 * 
 * Historial de revisiones:
 *   - 04/02/2025 - Creación del archivo.
 * 
 * @see ram_machine_simulator.h
 * 
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#ifndef I_INSTRUCTION_H_
#define I_INSTRUCTION_H_

#include <string>

class RamMachineSimulator;

/**
* @brief Interfaz base (Command) para todas las instrucciones de la máquina.
*/
class IInstruction {
public:
  /// Destructor virtual.
  virtual ~IInstruction() = default;

  /**
  * @brief Ejecuta la instrucción sobre la máquina RAM.
  * @param machine Referencia a la instancia de RamMachineSimulator.
  */
  virtual void Execute(RamMachineSimulator &machine) = 0;
  
};

#endif  // I_INSTRUCTION_H_
 