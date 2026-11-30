#include "functions_main.h"
#include <memory>
#include <string>
#include <unordered_set>

/**
 * @brief Convierte una cadena a mayúsculas.
 * @param str Cadena de entrada.
 * @return Cadena convertida a mayúsculas.
 */
std::string ToUpperCase(const std::string &str) {
  std::string result;
  for (char c : str) {
    result.push_back(
        static_cast<char>(std::toupper(static_cast<unsigned char>(c))));
  }
  return result;
}

/**
 * @brief Estructura auxiliar para parsear una línea del programa RAM.
 */
struct ParsedLine {
  std::string label;        ///< Etiqueta (si existe).
  std::string instruction;  ///< Instrucción.
  std::string operand;      ///< Operando (si existe).
};

/**
 * @brief Parsea una línea del programa RAM.
 * @param line Línea de texto a parsear.
 * @param parsed Referencia a la estructura donde se almacenarán los datos
 * parseados.
 * @return true si la línea es válida (no es comentario o vacía), false en caso
 * contrario.
 */
bool ParseProgramLine(const std::string &line, ParsedLine &parsed) {
  parsed.label.clear();
  parsed.instruction.clear();
  parsed.operand.clear();

  std::string trimmed = line;
  while (!trimmed.empty() &&
         std::isspace(static_cast<unsigned char>(trimmed.front()))) {
    trimmed.erase(trimmed.begin());
  }
  if (trimmed.empty() || trimmed.front() == '#') {
    return false;
  }

  size_t colon_pos = trimmed.find(':');
  if (colon_pos != std::string::npos) {
    parsed.label = trimmed.substr(0, colon_pos);
    trimmed.erase(0, colon_pos + 1);
    while (!trimmed.empty() &&
           std::isspace(static_cast<unsigned char>(trimmed.front()))) {
      trimmed.erase(trimmed.begin());
    }
  }

  size_t space_pos = trimmed.find(' ');
  if (space_pos == std::string::npos) {
    parsed.instruction = trimmed;
  } else {
    parsed.instruction = trimmed.substr(0, space_pos);
    trimmed.erase(0, space_pos + 1);
    while (!trimmed.empty() &&
           std::isspace(static_cast<unsigned char>(trimmed.front()))) {
      trimmed.erase(trimmed.begin());
    }
    parsed.operand = trimmed;
  }
  parsed.instruction = ToUpperCase(parsed.instruction);
  return true;
}

/**
 * @brief Crea el modo de direccionamiento apropiado a partir del operando.
 * @param operand Cadena que representa el operando.
 * @return Puntero único a un objeto IMemoryAddressingMode.
 * @throws std::runtime_error Si ocurre un error de sintaxis en el modo array.
 */
std::unique_ptr<IMemoryAddressingMode> CreateMemoryAddressingMode(
    const std::string &operand) {
  if (operand.empty()) return nullptr;

  try {
    if (operand[0] == '=') {
      // Modo inmediato: =valor
      return std::make_unique<ImmediateMemoryAddressingMode>(
          std::stoll(operand.substr(1)));
    }
    if (operand[0] == '*') {
      // Modo indirecto: *registro
      return std::make_unique<IndirectMemoryAddressingMode>(
          std::stoi(operand.substr(1)));
    }

    size_t bracket_pos = operand.find('[');
    if (bracket_pos != std::string::npos) {
      // Modo array: base[índice]
      int base_register = std::stoi(operand.substr(0, bracket_pos));

      size_t close_pos = operand.find(']', bracket_pos + 1);
      if (close_pos == std::string::npos) {
        throw std::runtime_error("Error de sintaxis en el modo array: " +
                                 operand);
      }

      int pos_register = std::stoi(operand.substr(bracket_pos + 1,
                                                  close_pos - bracket_pos - 1));

      return std::make_unique<ArrayMemoryAddressingMode>(base_register, pos_register);
    }

    // Modo directo: registro
    return std::make_unique<DirectMemoryAddressingMode>(std::stoi(operand));

  } catch (const std::exception &e) {
    throw std::runtime_error("Error al procesar el operando: " + operand +
                             " (" + e.what() + ")");
  }
}
/**
 * @brief Crea la instrucción adecuada a partir del nombre de la instrucción y
 * el operando.
 * @param instruction Nombre de la instrucción.
 * @param operand Cadena que representa el operando.
 * @return Puntero único a un objeto IInstruction.
 */
std::unique_ptr<IInstruction> CreateInstructionFromOperation(
    const std::string &instruction, const std::string &operand) {
  static const std::unordered_set<std::string> memoryInstructions = {
      "LOAD", "STORE", "ADD", "SUB", "MUL", "DIV", "READ", "WRITE", "EXP"};

  if (memoryInstructions.count(instruction)) {
    auto mode = CreateMemoryAddressingMode(operand);
    if (instruction == "LOAD")
      return std::make_unique<InstructionLoad>(std::move(mode));
    if (instruction == "STORE")
      return std::make_unique<InstructionStore>(std::move(mode));
    if (instruction == "ADD")
      return std::make_unique<InstructionAdd>(std::move(mode));
    if (instruction == "SUB")
      return std::make_unique<InstructionSub>(std::move(mode));
    if (instruction == "MUL")
      return std::make_unique<InstructionMul>(std::move(mode));
    if (instruction == "DIV")
      return std::make_unique<InstructionDiv>(std::move(mode));
    if (instruction == "READ")
      return std::make_unique<InstructionRead>(std::move(mode));
    if (instruction == "WRITE")
      return std::make_unique<InstructionWrite>(std::move(mode));
    if (instruction == "EXP")
      return std::make_unique<InstructionExp>(std::move(mode));
  }

  if (instruction == "JUMP") return std::make_unique<InstructionJump>(operand);
  if (instruction == "JZERO")
    return std::make_unique<InstructionJZero>(operand);
  if (instruction == "JGTZ") return std::make_unique<InstructionJgtz>(operand);
  if (instruction == "HALT") return std::make_unique<InstructionHalt>();

  return nullptr;
}

/**
 * @brief Carga un programa RAM desde un fichero de texto y lo añade a la
 * máquina.
 * @param filename Nombre del fichero con el programa RAM.
 * @param machine Referencia a la máquina RAM.
 * @throws std::runtime_error Si ocurre un error al abrir el fichero o se
 * encuentra una instrucción inválida.
 */
void LoadProgramFromFile(const std::string &filename,
                         RamMachineSimulator &machine) {
  std::ifstream fin(filename);
  if (!fin.is_open()) {
    throw std::runtime_error("No se pudo abrir el fichero de programa: " +
                             filename);
  }
  std::string line;
  size_t line_number = 0;
  while (std::getline(fin, line)) {
    line_number++;
    ParsedLine parsed;
    if (!ParseProgramLine(line, parsed)) {
      continue;
    }
    if (!parsed.label.empty()) {
      machine.AddLabel(parsed.label, machine.GetProgramInstructionsCount());
    }
    if (!parsed.instruction.empty()) {
      auto instr_ptr =
          CreateInstructionFromOperation(parsed.instruction, parsed.operand);
      if (!instr_ptr) {
        std::cerr << "Error: Instrucción inválida en línea " << line_number
                  << ": " << parsed.instruction << " " << parsed.operand
                  << std::endl;
        throw std::runtime_error("Instrucción inválida");
      }
      machine.AddInstruction(std::move(instr_ptr));
    }
  }
  fin.close();
}

/**
 * @brief Obtiene el tamaño de la cinta de entrada.
 * @param filename Nombre del fichero de cinta de entrada.
 * @return Tamaño de la cinta de entrada.
 * @throws std::runtime_error Si no se puede abrir el fichero.
 */
int GetInputTapeSize(const std::string &filename) {
  std::ifstream input_tape_file(filename);
  if (!input_tape_file.is_open()) {
    throw std::runtime_error(
        "No se pudo abrir el fichero de cinta de entrada.");
  }
  int size = 0;
  while (!input_tape_file.eof()) {
    long long value;
    input_tape_file >> value;
    if (!input_tape_file.fail()) {
      size++;
    }
  }
  input_tape_file.close();
  return size;
}