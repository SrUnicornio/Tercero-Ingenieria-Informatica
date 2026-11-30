#include "TodoCorrecto.h"

int main(int argc, char* argv[]) {
  if (argc != 3) {
    std::cerr << "Usage: " << argv[0] << " <input_file> <output_file>"
              << std::endl;
    return 1;
  }

  std::vector<std::string> program;
  std::vector<std::pair<std::string, int>> labels;
  funciona(argv[1], argv[2], program, labels);


  // Ejecutar el programa
  

  return 0;
}