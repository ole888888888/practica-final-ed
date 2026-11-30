/**
 * @file Estudiante.h
 * @brief Definición de la clase Estudiante.
 */

#include <set>
#include "include/Estudiante.h"
#include "include/Asignatura.h"

Estudiante::Estudiante() :id(0), nombre("NULL") {}

Estudiante::Estudiante(int id, const std::string& nombre) 
  :id(id), nombre(nombre) {}

int Estudiante::getId() const {
  return id;
}

std::string Estudiante::getNombre() const {
  return nombre;
}

bool Estudiante::operator<(const Estudiante& otro) const {
  return id < otro.id;
}
