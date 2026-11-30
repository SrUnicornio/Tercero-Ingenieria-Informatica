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
 * @file main.cpp
 * @brief Archivo principal que carga y ejecuta un programa RAM utilizando la clase RamMachineSimulator.
 * 
 * Historial de revisiones:
 *   - 04/02/2025 - Creación del archivo.
 * 
 * @see ram_machine_simulator.h
 * 
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#include "functions_main.h"

/**
* @brief Función principal.
* @param argc Número de argumentos de línea de comandos.
* @param argv Vector de argumentos. Se espera: <programa.ram> <cinta_entrada.txt> <cinta_salida.txt>.
* @return 0 si la ejecución fue exitosa, 1 en caso de error.
*/
int main(int argc, char* argv[]) {
  try {
    if (argc < 4) {
      std::cerr << "Uso: " << argv[0]
                << " <programa.ram> <cinta_entrada.txt> <cinta_salida.txt>\n";
      return 1;
    }
    std::string program_filename   = argv[1];
    std::string input_tape_filename = argv[2];
    std::string output_tape_filename = argv[3];
    // Tamaño de la cinta de entrada
    auto input_tape_size = GetInputTapeSize(input_tape_filename);
    RamMachineSimulator machine(100, input_tape_size);
    LoadProgramFromFile(program_filename, machine);
    machine.LoadInputTapeFromFile(input_tape_filename);
    machine.ExecuteProgram();
    machine.SaveOutputTapeToFile(output_tape_filename);

    std::cout << "Ejecución finalizada. Instrucciones ejecutadas: "
              << machine.GetExecutedInstructionCount() << std::endl;
  } catch (const std::exception &ex) {
    std::cerr << "Excepción: " << ex.what() << std::endl;
    return 1;
  }
  return 0;
}
