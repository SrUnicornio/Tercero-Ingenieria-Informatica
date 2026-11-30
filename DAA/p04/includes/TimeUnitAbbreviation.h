#ifndef TIME_UNIT_ABBREVIATION_H
#define TIME_UNIT_ABBREVIATION_H

#include <string>
#include <chrono>

// Declaración genérica (no definida)
template <typename T>
std::string GetTimeUnitAbbreviation();

// Especialización para minutos
template <>
std::string GetTimeUnitAbbreviation<std::chrono::minutes>() {
  return "min";
}

// Especialización para segundos
template <>
std::string GetTimeUnitAbbreviation<std::chrono::seconds>() {
  return "s";
}

// Especialización para milisegundos
template <>
std::string GetTimeUnitAbbreviation<std::chrono::milliseconds>() {
  return "ms";
}

// Especialización para microsegundos
template <>
std::string GetTimeUnitAbbreviation<std::chrono::microseconds>() {
  return "µs";
}

// Especialización para nanosegundos
template <>
std::string GetTimeUnitAbbreviation<std::chrono::nanoseconds>() {
  return "ns";
}

#endif  // TIME_UNIT_ABBREVIATION_H
