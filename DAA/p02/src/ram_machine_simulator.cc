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
 * @brief
 *
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */
#include "ram_machine_simulator.h"

#include <fstream>
#include <iostream>

long long RamMachineSimulator::GetAccumulatorRegister() const {
  // return accumulator_register_;
  return register_memory_[0][0];
}

void RamMachineSimulator::SetAccumulatorRegister(long long value) {
  accumulator_register_ = value;
  register_memory_[0][0] = value;
}

long long RamMachineSimulator::GetRegisterCellValue(size_t register_index,
                                                    size_t cell_index) const {
  if (register_index >= register_memory_.size()) {
    throw std::out_of_range("Invalid register index");
  }
  if (cell_index >= register_memory_[register_index].size()) {
    throw std::out_of_range("Invalid cell index");
  }
  return register_memory_[register_index][cell_index];
}

void RamMachineSimulator::SetRegisterCellValue(size_t register_index,
                                               size_t cell_index,
                                               long long value) {
  if (register_index >= register_memory_.size()) {
    throw std::out_of_range("Invalid register index");
  }
  if (cell_index >= register_memory_[register_index].size()) {
    throw std::out_of_range("Invalid cell index");
  }
  register_memory_[register_index][cell_index] = value;
}

size_t RamMachineSimulator::GetProgramCounter() const {
  return program_counter_;
}

void RamMachineSimulator::SetProgramCounter(size_t new_pc) {
  program_counter_ = new_pc;
}

void RamMachineSimulator::AddInstruction(
    std::unique_ptr<IInstruction> instruction) {
  program_instructions_.push_back(std::move(instruction));
}

size_t RamMachineSimulator::GetProgramInstructionsCount() const {
  return program_instructions_.size();
}

void RamMachineSimulator::IncrementExecutedInstructionCount() {
  executed_instruction_count_++;
}

long long RamMachineSimulator::ReadFromInputTape() {
  if (input_tape_position_ >= input_tape_data_.size()) {
    throw std::runtime_error("Input tape is empty");
  }
  return input_tape_data_[input_tape_position_++];
}

void RamMachineSimulator::WriteToOutputTape(long long value) {
  output_tape_data_.push_back(value);
}

bool RamMachineSimulator::HasLabel(const std::string &label) const {
  return label_to_index_map_.find(label) != label_to_index_map_.end();
}

size_t RamMachineSimulator::GetInstructionIndexForLabel(
    const std::string &label) const {
  auto it = label_to_index_map_.find(label);
  if (it == label_to_index_map_.end()) {
    throw std::runtime_error("Label not found: " + label);
  }
  return it->second;
}

void RamMachineSimulator::AddLabel(const std::string &label,
                                   size_t instruction_index) {
  if (HasLabel(label)) {
    throw std::runtime_error("Duplicate label: " + label);
  }
  label_to_index_map_[label] = instruction_index;
}

void RamMachineSimulator::LoadInputTapeFromFile(const std::string &filename) {
  std::ifstream fin(filename);
  if (!fin.is_open()) {
    throw std::runtime_error("Could not open input tape file: " + filename);
  }
  long long value;
  while (fin >> value) {
    input_tape_data_.push_back(value);
  }
  fin.close();
}

void RamMachineSimulator::SaveOutputTapeToFile(const std::string &filename) {
  std::ofstream fout(filename);
  if (!fout.is_open()) {
    throw std::runtime_error("Could not open output tape file: " + filename);
  }
  for (long long value : output_tape_data_) {
    fout << value << std::endl;
  }
  fout.close();
}

void RamMachineSimulator::ExecuteProgram() {
  program_counter_ = 0;
  executed_instruction_count_ = 0;
  while (program_counter_ < program_instructions_.size()) {
    size_t current_pc = program_counter_;
    program_instructions_[program_counter_]->Execute(*this);
    if (program_counter_ == current_pc) {
      // Si la instrucción no modificó el PC, lo incrementamos.
      ++program_counter_;
    }
  }
}

size_t RamMachineSimulator::GetExecutedInstructionCount() const {
  return executed_instruction_count_;
}