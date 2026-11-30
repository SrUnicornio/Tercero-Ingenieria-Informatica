#ifndef FUNCTIONS_MAIN_H_
#define FUNCTIONS_MAIN_H_
#include <cctype>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>

#include "ram_machine_simulator.h"

// Modos de direccionamiento
#include "array_memory_addressing_mode.h"
#include "direct_memory_addressing_mode.h"
#include "immediate_memory_addressing_mode.h"
#include "indirect_memory_addressing_mode.h"

// Instrucciones
#include "instructions_jumps.h"
#include "instructions_load_store_add.h"
#include "instructions_read_write.h"
#include "instructions_sub_mul_div.h"
#include "instructions_exponentiation.h"

struct ParsedLine;

std::string ToUpperCase(const std::string &str);
bool ParseProgramLine(const std::string &line, ParsedLine &parsed);
std::unique_ptr<IMemoryAddressingMode> CreateMemoryAddressingMode(
    const std::string &operand);
void LoadProgramFromFile(const std::string &filename,
                         RamMachineSimulator &machine);
std::unique_ptr<IInstruction> CreateInstructionFromOperation(
    const std::string &instruction, const std::string &operand);
int GetInputTapeSize(const std::string &filename);
#endif  // FUNCTIONS_MAIN_H_