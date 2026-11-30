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
 * @file ram_machine_simulator.h
 * @brief Declara la clase principal que simula la máquina RAM, incluyendo memoria, cintas de E/S y programa.
 * 
 * Historial de revisiones:
 *   - 04/02/2025 - Creación del archivo.
 * 
 * @see i_instruction.h
 * 
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#ifndef RAM_MACHINE_SIMULATOR_H_
#define RAM_MACHINE_SIMULATOR_H_

#include <vector>
#include <string>
#include <memory>
#include <unordered_map>
#include "i_instruction.h"

/**
* @brief Clase que representa la máquina RAM.
*/
class RamMachineSimulator {
public:
  /**
  * @brief Constructor.
  * @param number_of_registers Número inicial de registros.
  */
 explicit RamMachineSimulator(size_t number_of_registers = 100, size_t number_of_cells = 0) {
   register_memory_.resize(number_of_registers);
   for (auto &reg : register_memory_) {
     reg.resize(number_of_cells);
   }
 }

  /**
  * @brief Obtiene el valor del acumulador.
  * @return Valor del acumulador.
  */
  long long GetAccumulatorRegister() const;

  /**
  * @brief Asigna un nuevo valor al acumulador.
  * @param value Valor a asignar.
  */
  void SetAccumulatorRegister(long long value);

  /**
  * @brief Obtiene el valor almacenado en una celda específica de un registro.
  * @param register_index Índice del registro.
  * @param cell_index Índice de la celda dentro del registro.
  * @return Valor almacenado.
  * @throws std::out_of_range Si alguno de los índices es inválido.
  */
  long long GetRegisterCellValue(size_t register_index, size_t cell_index) const;

  /**
   * @brief Obtiene el valor almacenado en un registro.
   * @param register_index Índice del registro.
   * @return Valor almacenado.
   * @throws std::out_of_range Si el índice del registro es inválido.
   */
  long long GetRegisterValue(size_t register_index) const {
    return GetRegisterCellValue(register_index, 0);
  }
  
  /**
  * @brief Asigna un valor a una celda específica de un registro.
  * @param register_index Índice del registro.
  * @param cell_index Índice de la celda.
  * @param value Valor a asignar.
  * @throws std::out_of_range Si el índice del registro es inválido.
  */
  void SetRegisterCellValue(size_t register_index, size_t cell_index, long long value);

  /**
  * @brief Obtiene el valor actual del contador de programa.
  * @return Valor del contador de programa.
  */
  size_t GetProgramCounter() const;

  /**
  * @brief Establece el contador de programa.
  * @param new_pc Nuevo valor para el contador de programa.
  */
  void SetProgramCounter(size_t new_pc);

  /**
  * @brief Registra una etiqueta asociada a un índice de instrucción.
  * @param label Etiqueta.
  * @param instruction_index Índice de instrucción correspondiente.
  */
  void AddLabel(const std::string &label, size_t instruction_index);

  /**
  * @brief Verifica si una etiqueta está registrada.
  * @param label Etiqueta a buscar.
  * @return true si la etiqueta existe, false en caso contrario.
  */
  bool HasLabel(const std::string &label) const;

  /**
  * @brief Obtiene el índice de instrucción asociado a una etiqueta.
  * @param label Etiqueta.
  * @return Índice de instrucción.
  * @throws std::runtime_error Si la etiqueta no existe.
  */
  size_t GetInstructionIndexForLabel(const std::string &label) const;

  /**
  * @brief Agrega una instrucción al programa.
  * @param instruction Puntero único a la instrucción.
  */
  void AddInstruction(std::unique_ptr<IInstruction> instruction);

  /**
  * @brief Obtiene la cantidad total de instrucciones en el programa.
  * @return Número de instrucciones.
  */
  size_t GetProgramInstructionsCount() const;

  /**
  * @brief Carga la cinta de entrada desde un fichero.
  * @param filename Nombre del fichero de entrada.
  * @throws std::runtime_error Si el fichero no se puede abrir.
  */
  void LoadInputTapeFromFile(const std::string &filename);

  /**
  * @brief Guarda la cinta de salida en un fichero.
  * @param filename Nombre del fichero de salida.
  * @throws std::runtime_error Si el fichero no se puede abrir.
  */
  void SaveOutputTapeToFile(const std::string &filename);

  /**
  * @brief Lee un valor de la cinta de entrada.
  * @return Valor leído.
  * @throws std::runtime_error Si la cinta de entrada está vacía.
  */
  long long ReadFromInputTape();

  /**
  * @brief Escribe un valor en la cinta de salida.
  * @param value Valor a escribir.
  */
  void WriteToOutputTape(long long value);

  /**
  * @brief Ejecuta el programa cargado.
  */
  void ExecuteProgram();

  /**
  * @brief Incrementa el contador de instrucciones ejecutadas.
  */
  void IncrementExecutedInstructionCount();

  /**
  * @brief Obtiene el número de instrucciones ejecutadas.
  * @return Cantidad de instrucciones ejecutadas.
  */
  size_t GetExecutedInstructionCount() const;

  /**
   * Get instruction 
   * @param index
   * @return 
   */
  IInstruction* GetInstruction(size_t index) const {
    return program_instructions_[index].get();
  }
private:
  std::vector<std::vector<long long>> register_memory_;              ///< Memoria de registros.
  long long accumulator_register_ = 0;                               ///< Acumulador (R0).
  std::vector<std::unique_ptr<IInstruction>> program_instructions_;  ///< Lista de instrucciones.
  std::unordered_map<std::string, size_t> label_to_index_map_;       ///< Mapeo de etiquetas a índices.
  std::vector<long long> input_tape_data_;                           ///< Cinta de entrada.
  std::vector<long long> output_tape_data_;                          ///< Cinta de salida.
  size_t input_tape_position_ = 0;                                   ///< Posición en la cinta de entrada.
  size_t program_counter_ = 0;                                       ///< Contador de programa.
  size_t executed_instruction_count_ = 0;                            ///< Contador de instrucciones ejecutadas.
};

#endif  // RAM_MACHINE_SIMULATOR_H_
