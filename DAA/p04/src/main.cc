/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Diseño y Análisis de Algoritmos
 * Curso: 3º
 * Práctica 4. Experimentación con Programación Dinámica
 *
 * @authors
 *   Gerard Antony Caramazza Vilá <alu0101229775@ull.edu.es>
 *   Álvaro Pérez Ramos <alu0101574042@ull.edu.es>
 *
 * @date 18/03/2025
 *
 * @file main.cpp
 * @brief Punto de entrada de la aplicación TSP.
 *
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#include "BruteForceTSP.h"
#include "DynamicProgrammingTSP.h"
#include "graph.h"
#include "GreedyTSP.h"
#include "InstanceGenerator.h"
#include "MixtoTSP.h"                 // MOD 18/03/2025 12:00
#include "TimeUnit.h"
#include "TimeUnitAbbreviation.h"
#include <chrono>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Tiempo límite de ejecución: 5 minutos = 300000 ms = 300000000 µs.
const int minutes = 5;

// Convierte 5 minutos a la unidad definida en time_unit (TimeUnit.h).
// const long long time_limit = 60000 * minutes;  // Milisegundos
const long long time_limit = std::chrono::duration_cast<time_unit>(std::chrono::minutes(minutes)).count();

// Obtiene la abreviatura de la unidad definida en time_unit.
std::string time_unit_abbreviation = GetTimeUnitAbbreviation<time_unit>();

// Estructura para almacenar el resumen de cada instancia (modo bulk)
struct InstanceResult {
  std::string instanceName;
  double bruteValue;
  long long bruteTime;
  double dpValue;
  long long dpTime;
  double greedyValue;
  long long greedyTime;
  double mixtoValue;
  long long mixtoTime;
};

// Función auxiliar para imprimir la tabla individual (por instancia)
void printIndividualTable(const Graph &tsp_graph,
                          const std::pair<std::vector<int>, long long> &brute_result,
                          const std::pair<std::vector<int>, long long> &dp_result,
                          const std::pair<std::vector<int>, long long> &greedy_result,
                          const std::pair<std::vector<int>, long long> &mixto_result,
                          long long time_limit,
                          const BruteForceTSP &brute_solver) {
  // Imprimir cabecera de la tabla individual
  std::cout << std::string(75, '-') << std::endl
            << std::setw(18) << std::left << "Algoritmo"
            << std::setw(30) << std::left << "Ruta"
            << std::setw(15) << std::left << "Distancia"
            << std::setw(15) << std::left << "Tiempo (" + time_unit_abbreviation + ")"
            << std::endl
            << std::string(75, '-') << std::endl;
  
  auto print_result = [&](const std::string &algorithm_name,
                            const std::pair<std::vector<int>, long long> &result) {
    std::ostringstream route_stream;
    for (int city : result.first) {
      route_stream << tsp_graph.GetCityName(city) << " ";
    }
    std::string route_str = route_stream.str();
    double distance = 0.0;
    if (!result.first.empty()) {
      // Se utiliza el método CalculateRouteDistance (heredado por todos los algoritmos)
      distance = brute_solver.CalculateRouteDistance(tsp_graph, result.first);
    }
    std::cout << std::setw(18) << std::left << algorithm_name
              << std::setw(30) << std::left << route_str
              << std::setw(15) << std::left << distance
              << std::setw(15) << std::left 
              << (result.second >= time_limit ? std::string("EXCESIVO") : std::to_string(result.second))
              << std::endl;
  };

  print_result("Fuerza Bruta", brute_result);
  print_result("Prog. Dinamica", dp_result);
  print_result("Voraz", greedy_result);
  print_result("Mixto", mixto_result);

  std::cout << std::string(75, '-') << std::endl;
  std::cout << "⚠ [ADVERTENCIA]: Límite de tiempo de ejecución de cada algoritmo establecido como EXCESIVO en >" + std::to_string(minutes) + "min (" + std::to_string(time_limit)  + time_unit_abbreviation + ")" << std::endl << std::endl;
}

int main(int argc, char *argv[]) {
  // Verificar que se proporcionen los argumentos mínimos.
  if (argc < 2) {
    std::cerr << "(i) Uso: " << argv[0]
              << " [ -g <num_nodos> [<num_instancias> [<fichero_salida>]] | -b <ruta_directorio_instancias> | <ruta_fichero_instancia> ]"
              << std::endl;
    return 1;
  }

  std::string mode = argv[1];

  // Modo de generación de instancia (-g)
  if (mode == "-g" || mode == "--generate") {
    if (argc < 3 || argc > 5) {
      std::cerr << "(i) Uso: " << argv[0] << " -g <num_nodos> [<num_instancias> [<fichero_salida>]]" << std::endl;
      return 1;
    }
    int num_cities = std::stoi(argv[2]);
    int num_instances = 1;  // Valor por defecto
    std::string output_file = "";  // Opcional

    if (argc == 3) {
      // Solo se indica num_cities
      num_instances = 1;
    } else if (argc == 4) {
      // Se intenta interpretar argv[3] como número de instancias.
      try {
        num_instances = std::stoi(argv[3]);
      } catch (...) {
        // Si falla, se asume que es el nombre del fichero de salida y se genera una única instancia.
        output_file = argv[3];
        num_instances = 1;
      }
    } else if (argc == 5) {
      // Se indica número de instancias y un fichero de salida.
      num_instances = std::stoi(argv[3]);
      output_file = argv[4];
    }

    // Si se solicitan varias instancias y se ha indicado un fichero de salida, se emite una advertencia y se ignora.
    if (num_instances > 1 && !output_file.empty()) {
      std::cerr << "⚠ [ADVERTENCIA]: Se ha indicado un nombre de fichero de salida, pero se solicita la generación de varias instancias. Se ignorará el nombre indicado." << std::endl;
      output_file = "";
    }

    InstanceGenerator instance_generator;
    if (num_instances == 1) {
      // Si no se indicó fichero de salida, usar el formato por defecto: "{num_cities}_nodos.txt"
      if (output_file.empty()) {
        // output_file = "../tests/" + std::to_string(num_cities) + "_nodos.txt";
        std::ostringstream fileNameStream;
        fileNameStream << std::setw(2) << std::setfill('0') << std::to_string(num_cities) << "_nodos.txt";
        output_file = "../tests/" + fileNameStream.str();
      }
      if (instance_generator.GenerateInstance(num_cities, output_file)) {
        std::cout << "✔ Instancia generada correctamente en: " << output_file << std::endl;
      } else {
        std::cerr << "✘ [ERROR] No se pudo generar la instancia." << std::endl;
        return 1;
      }
    } else {
      // Generar múltiples instancias: se crea un fichero para cada instancia
      for (int i = 1; i <= num_instances; i++) {
        // std::string output_file = "../tests/" + std::to_string(num_cities) + "_nodos_" + std::to_string(i) + ".txt";
        std::ostringstream fileNameStream;
        fileNameStream << std::setw(2) << std::setfill('0') << std::to_string(num_cities) << "_nodos_" << i << ".txt";
        output_file = "../tests/" + fileNameStream.str();
        if (!instance_generator.GenerateInstance(num_cities, output_file)) {
          std::cerr << "✘ [ERROR] No se pudo generar la instancia " << i << std::endl;
          return 1;
        } else {
          std::cout << "✔ Instancia " << i << " generada correctamente en: " << output_file << std::endl;
        }
      }
    }
    return 0;
  }
  // Modo bulk: procesar todas las instancias en un directorio
  else if (mode == "-b" || mode == "--bulk") {
    if (argc < 3) {
      std::cerr << "(i) Uso: " << argv[0] << " -b <ruta_directorio_instancias>" << std::endl;
      return 1;
    }
    namespace fs = std::filesystem;
    std::string directory_path = argv[2];
    
    // Vector para almacenar resultados resumen de cada instancia
    std::vector<InstanceResult> summary_results;
    
    // Recorrer cada fichero en el directorio y, para cada uno, imprimir la tabla individual
    for (const auto &entry : fs::directory_iterator(directory_path)) {
      if (entry.is_regular_file()) {
        std::string instance_file = entry.path().string();
        Graph graph;
        if (!graph.LoadFromFile(instance_file)) {
          std::cerr << "✘ [ERROR] No se pudo cargar la instancia: " << instance_file << std::endl;
          continue;
        }
        
        // Crear instancias de los algoritmos
        BruteForceTSP bruteForce;
        DynamicProgrammingTSP dp;
        GreedyTSP greedy;
        MixtoTSP mixto;
        
        // Ejecutar los algoritmos
        auto brute_result = bruteForce.Solve(graph, time_limit);
        auto dp_result = dp.Solve(graph, time_limit);
        auto greedy_result = greedy.Solve(graph, time_limit);
        auto mixto_result = mixto.Solve(graph, time_limit);
        
        // Calcular la distancia total de cada ruta
        double brute_distance = bruteForce.CalculateRouteDistance(graph, brute_result.first);
        double dp_distance = dp.CalculateRouteDistance(graph, dp_result.first);
        double greedy_distance = greedy.CalculateRouteDistance(graph, greedy_result.first);
        double mixto_distance = mixto.CalculateRouteDistance(graph, mixto_result.first);
        
        // Imprimir la tabla individual para esta instancia
        std::cout << "\n(i) Resultados para instancia: " << entry.path().filename().string() << std::endl;
        printIndividualTable(graph, brute_result, dp_result, greedy_result, mixto_result, time_limit, bruteForce);
        
        // Almacenar el resumen de resultados
        summary_results.push_back({entry.path().filename().string(),
                                  brute_distance, brute_result.second,
                                  dp_distance, dp_result.second,
                                  greedy_distance, greedy_result.second,
                                  mixto_distance, mixto_result.second});
      }
    }
    
    // Imprimir la tabla resumen final con todas las instancias
    std::cout << "\n(i) Tabla resumen de todas las instancias:" << std::endl;
    std::cout << std::string(193, '-') << std::endl
              << std::setw(20) << std::left << "Instancia"
              << std::setw(22) << std::left << "Valor Fuerza Bruta"
              << std::setw(28) << std::left << "Tiempo Fuerza Bruta (" + time_unit_abbreviation + ")"
              << std::setw(25) << std::left << "Valor Prog. Dinámica"
              << std::setw(32) << std::left << "Tiempo Prog. Dinámica (" + time_unit_abbreviation + ")"
              << std::setw(15) << std::left << "Valor Voraz"
              << std::setw(20) << std::left << "Tiempo Voraz (" + time_unit_abbreviation + ")"
              << std::setw(15) << std::left << "Valor Mixto"
              << std::setw(20) << std::left << "Tiempo Mixto (" + time_unit_abbreviation + ")" << std::endl
              << std::string(193, '-') << std::endl;
    for (const auto &res : summary_results) {
      std::cout << std::setw(20) << std::left << res.instanceName
                << std::setw(22) << std::left << res.bruteValue
                << std::setw(28) << std::left << (res.bruteTime >= time_limit ? std::string("EXCESIVO") : std::to_string(res.bruteTime))
                << std::setw(24) << std::left << res.dpValue
                << std::setw(31) << std::left << (res.dpTime >= time_limit ? std::string("EXCESIVO") : std::to_string(res.dpTime))
                << std::setw(15) << std::left << res.greedyValue
                << std::setw(20) << std::left << (res.greedyTime >= time_limit ? std::string("EXCESIVO") : std::to_string(res.greedyTime))
                << std::setw(15) << std::left << res.mixtoValue
                << std::setw(20) << std::left << (res.mixtoTime >= time_limit ? std::string("EXCESIVO") : std::to_string(res.mixtoTime))
                << std::endl;
    }
    std::cout << std::string(193, '-') << std::endl;
    std::cout << "⚠ [ADVERTENCIA]: Límite de tiempo de ejecución de cada algoritmo establecido como EXCESIVO en >" + std::to_string(minutes) + "min (" + std::to_string(time_limit)  + time_unit_abbreviation + ")" << std::endl << std::endl;
    return 0;
  }
  
  // Modo individual: procesar una única instancia
  std::string instance_file = argv[1];
  Graph tsp_graph;
  if (!tsp_graph.LoadFromFile(instance_file)) {
    std::cerr << "✘ [ERROR] No se pudo cargar la instancia TSP." << std::endl;
    return 1;
  }
  
  // Crear instancias de los algoritmos
  BruteForceTSP brute_force_solver;
  GreedyTSP greedy_solver;
  DynamicProgrammingTSP dp_solver;
  MixtoTSP mixto_solver;
  
  // Ejecutar los algoritmos
  auto brute_force_result = brute_force_solver.Solve(tsp_graph, time_limit);
  auto greedy_result = greedy_solver.Solve(tsp_graph, time_limit);
  auto dp_result = dp_solver.Solve(tsp_graph, time_limit);
  auto mixto_result = mixto_solver.Solve(tsp_graph, time_limit);
  
  // Imprimir la tabla individual para la instancia
  std::cout << "\n(i) Resultados para la instancia: " << instance_file << std::endl;
  printIndividualTable(tsp_graph, brute_force_result, dp_result, greedy_result, mixto_result, time_limit, brute_force_solver);
  
  return 0;
}
 