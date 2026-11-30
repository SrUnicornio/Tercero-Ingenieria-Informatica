
#ifndef ASSEMBLER_VALIDATOR_H
#define ASSEMBLER_VALIDATOR_H

#include <fstream>
#include <iostream>
#include <memory>
#include <regex>
#include <string>
#include <vector>

/**
 * @brief Interfaz base para estrategias de validación.
 */
class ValidationStrategy {
 public:
  virtual bool validate(const std::string& line, int lineNumber) const = 0;
  virtual ~ValidationStrategy() = default;
};

/**
 * @brief Estrategia para verificar que no hay dos etiquetas en la misma línea.
 */
class NoTwoLabelsStrategy : public ValidationStrategy {
 public:
  bool validate(const std::string& line, int lineNumber) const override;
};

/**
 * @brief Estrategia para verificar que no hay dos instrucciones en la misma
 * línea.
 */
class NoTwoInstructionsStrategy : public ValidationStrategy {
 public:
  bool validate(const std::string& line, int lineNumber) const override;
};

/**
 * @brief Estrategia para verificar que no hay una instruccion seguida de una
 * etiqueta
 */
class NoInstructiosLabelStrategy : public ValidationStrategy {
 public:
  bool validate(const std::string& line, int lineNumber) const override;
};

/**
 * @brief Clase para manejar las validaciones usando estrategias.
 */
class AssemblerValidator {
 private:
  std::vector<std::unique_ptr<ValidationStrategy>> strategies;

 public:
  void addStrategy(std::unique_ptr<ValidationStrategy> strategy) {
    strategies.push_back(std::move(strategy));
  }

  bool validate(const std::vector<std::string>& program) {
    for (size_t i = 0; i < program.size(); ++i) {
      for (const auto& strategy : strategies) {
        if (!strategy->validate(program[i], i + 1)) {
          return false;
        }
      }
    }
    return true;
  }
};

#endif  // ASSEMBLER_VALIDATOR_H

bool NoTwoLabelsStrategy::validate(const std::string& line,
                                   int lineNumber) const {
  std::regex labelRegex(R"(^\s*([A-Za-z_]\w*):\s*(.*)?)");
  std::smatch match;
  if (std::regex_match(line, match, labelRegex) &&
      match[2].str().find(":") != std::string::npos) {
    std::cerr << "Error en línea " << lineNumber
              << ": Más de una etiqueta en la misma línea.\n";
    std::cerr << "Instruccion: " << line << std::endl;
    return false;
  }
  return true;
}

bool NoTwoInstructionsStrategy::validate(const std::string& line,
                                         int lineNumber) const {
  std::regex instructionRegex(
      R"(\b(LOAD|STORE|ADD|SUB|MUL|DIV|READ|WRITE|JUMP|JGTZ|JZERO|HALT)\b)");
  std::sregex_iterator iter(line.begin(), line.end(), instructionRegex);
  std::sregex_iterator end;
  if (std::distance(iter, end) > 1) {
    std::cerr << "Error en línea " << lineNumber
              << ": Más de una instrucción en la misma línea.\n";
    std::cerr << "Instruccion: " << line << std::endl;
    return false;
  }
  return true;
}

bool NoInstructiosLabelStrategy::validate(const std::string& line,
                                          int lineNumber) const {
  std::regex instructionLabel(
      R"(^\s*(LOAD|STORE|ADD|SUB|MUL|DIV|READ|WRITE|JUMP|JGTZ|JZERO|HALT)\s+[A-Za-z_]\w*:.*$)");
  std::smatch match;

  if (std::regex_match(line, match, instructionLabel)) {
    std::cerr << "Error en línea " << lineNumber
              << ": Instrucción seguida de una etiqueta.\n";
    std::cerr << "Instruccion: " << line << std::endl;
    return false;
  }

  return true;
}

#ifndef DEBUGGER_H
#define DEBUGGER_H

#include <fstream>
#include <iostream>
#include <vector>

class Debugger {
 public:
  static void logProgramState(
      const std::string& file_name, const std::vector<std::string>& program,
      const std::vector<std::pair<std::string, int>>& labels);
};

#endif  // DEBUGGER_H

void Debugger::logProgramState(
    const std::string& file_name, const std::vector<std::string>& program,
    const std::vector<std::pair<std::string, int>>& labels) {
  std::ofstream file(file_name);
  for (const auto& label : labels) {
    file << "Label: " << label.first << " PC: " << label.second << std::endl;
  }
  for (const auto& instruction : program) {
    file << "Instruction: " << instruction << std::endl;
  }
}

#ifndef FILE_PROCESSOR_H
#define FILE_PROCESSOR_H

#include <fstream>
#include <iostream>
#include <regex>
#include <vector>

class FileProcessor {
 public:
  static void processFile(const std::string& input_file,
                          const std::string& output_file);
};

#endif  // FILE_PROCESSOR_H

/**
 * @brief Process a file by removing comments and empty lines
 * @param input_file file to be processed
 * @param output_file file to write the processed content
 */
void FileProcessor::processFile(const std::string& input_file,
                                const std::string& output_file) {
  std::ifstream file(input_file);
  std::ofstream output(output_file);
  std::string line;
  const std::regex kComments("^#.*");

  while (std::getline(file, line)) {
    std::transform(line.begin(), line.end(), line.begin(), ::toupper);
    if (std::regex_match(line, kComments) || line.empty()) {
      continue;
    }
    output << line << std::endl;
  }
  std::cout << "File processed successfully: Comments and empty lines removed"
            << std::endl;
}

#ifndef INSTRUCTION_CHECKER_H
#define INSTRUCTION_CHECKER_H

#include <regex>
#include <string>

/**
 * @brief Regural expression to check if an instruction is valid
 */
const std::regex kInstructionRegex(
    R"(^\s*(\w+:)?\s*(LOAD|STORE|ADD|SUB|MUL|DIV|READ|WRITE|JUMP|JGTZ|JZERO|HALT)(\s.*|$))");

/**
 * @brief Valida si la instruccion esta bien o mal escrita
 */
class InstructionChecker {
 public:
  static bool isValidInstruction(const std::string& instruction);
};

#endif  // INSTRUCTION_CHECKER_H

/**
 * @brief Check if a given instruction is valid
 * @param instruction instruction to be checked
 * @return true if the instruction is valid, false otherwise
 */
bool InstructionChecker::isValidInstruction(const std::string& instruction) {
  return std::regex_match(instruction, kInstructionRegex);
}

#ifndef JUMP_VALIDATOR_H
#define JUMP_VALIDATOR_H

#include <iostream>
#include <regex>
#include <vector>

/**
 * @brief Regural expression to check if an instruction is a jump instruction
 * having a label
 */
// const std::regex kJumpRegex(R"(^\s*(JUMP|JGTZ|JZERO)\s+(\w+)\s*$)");

class JumpValidator {
 public:
  static bool checkJumpLabels(
      const std::vector<std::string>& program,
      const std::vector<std::pair<std::string, int>>& labels);
};

#endif  // JUMP_VALIDATOR_H#ifndef JUMP_VALIDATOR_H

const std::regex kJumpRegex(R"(^\s*(JUMP|JGTZ|JZERO)\s+(\w+)\s*$)");

/**
 * @brief Check if all jump labels are defined in the program
 * @param program full instruction program
 * @param labels labels of the program, if exist
 * @return true if all jump labels are defined, false otherwise
 */
bool JumpValidator::checkJumpLabels(
    const std::vector<std::string>& program,
    const std::vector<std::pair<std::string, int>>& labels) {
  for (size_t i = 0; i < program.size(); i++) {
    std::smatch match;
    if (std::regex_search(program[i], match, kJumpRegex)) {
      std::string jumpLabel = match[2];
      // ⚠️ Error: El JUMP no tiene etiqueta destino
      if (jumpLabel.empty()) {
        std::cerr << "Compilation failed\n"
                  << "Error: Missing label after '" << match[1] << "' in line "
                  << i + 1 << "\n"
                  << "Instruction: " << program[i] << std::endl;
        return false;
      }

      bool labelExists = false;
      for (const auto& label : labels) {
        if (label.first == jumpLabel) {
          labelExists = true;
          break;
        }
      }

      // ⚠️ Error: La etiqueta no existe en la lista de etiquetas
      if (!labelExists) {
        std::cerr << "Compilation failed\n"
                  << "Error: Undefined label '" << jumpLabel << "' in line "
                  << i + 1 << "\n"
                  << "Instruction: " << program[i] << std::endl;
        return false;
      }
    }
  }
  return true;
}

#ifndef PROGRAM_LOADER_H
#define PROGRAM_LOADER_H

#include <fstream>
#include <iostream>
#include <regex>
#include <vector>

class ProgramLoader {
 public:
  static void loadProgram(const std::string& file_name,
                          std::vector<std::string>& program,
                          std::vector<std::pair<std::string, int>>& labels);
};

#endif  // PROGRAM_LOADER_H

/**
 * @brief Regural expression to check if a line have a label
 */
const std::regex kLabelRegex(R"(^\s*([A-Z_]\w*):)");

/**
 * @brief Load a program from a file
 * @param file_name file to load the program
 * @param program vector to store the program
 * @param labels vector to store the labels of the program
 */
void ProgramLoader::loadProgram(
    const std::string& file_name, std::vector<std::string>& program,
    std::vector<std::pair<std::string, int>>& labels) {
  std::ifstream file(file_name);
  std::string line;

  while (std::getline(file, line)) {
    program.push_back(line);
    std::smatch match;
    if (std::regex_search(line, match, kLabelRegex)) {
      std::string label = match[1];
      labels.push_back({label, program.size() - 1});
    }
  }
  std::cout << "Program loaded successfully" << std::endl;
}

void funciona(std::string input_file, std::string output_file,
              std::vector<std::string>& program,
              std::vector<std::pair<std::string, int>>& labels) {
  // Procesar el archivo
  FileProcessor::processFile("input.txt", "output.txt");

  // Cargar el programa
  ProgramLoader::loadProgram("output.txt", program, labels);

  // Validar instrucciones
  for (const auto& instruction : program) {
    if (!InstructionChecker::isValidInstruction(instruction)) {
      std::cerr << "Error: Invalid instruction -> " << instruction << std::endl;
      return;
    }
  }

  // Validar etiquetas en saltos
  if (!JumpValidator::checkJumpLabels(program, labels)) {
    return;
  }

  // Guardar estado en un archivo de depuración
  Debugger::logProgramState("debug.txt", program, labels);

  AssemblerValidator validator;
  validator.addStrategy(std::make_unique<NoTwoLabelsStrategy>());
  validator.addStrategy(std::make_unique<NoTwoInstructionsStrategy>());
  validator.addStrategy(std::make_unique<NoInstructiosLabelStrategy>());

  if (!validator.validate(program)) {
    std::cerr << "Errores encontrados en el programa." << std::endl;
    return;
  }

  std::cout << "Programa validado correctamente." << std::endl;
}
