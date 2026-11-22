/**
 * @file Asignatura.cpp
 * @brief Definicion de la clase Asignatura
 */

#include "include/Asignatura.h"

Asignatura::Asignatura():codigo("NULL"), nombre("NULL") {}

Asignatura::Asignatura(const std::string& codigo, const std::string& nombre)
  : codigo(codigo), nombre(nombre) {}

bool Asignatura::operator<(const Asignatura& otro) {
  return codigo < otro.codigo;
}

