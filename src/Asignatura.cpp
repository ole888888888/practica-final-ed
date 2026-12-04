/**
 * @file Asignatura.cpp
 * @brief Definicion de la clase Asignatura.
 */

#include <iostream>
#include "include/Asignatura.h"
#include "include/Estudiante.h"

  // Los string se inicializan a "" por defecto.
  Asignatura(){}

  //Constructor con dos parametros
  Asignatura(const std::string& codigo, const std::string& nombre) : codigo(codigo), nombre(nombre){}

  //Devuelve si una asignatura es menor a otra.
  bool operator<(const Asignatura& otro) const {
    return codigo < otro.codigo;
  }

  std::ostream& operator<<(std::operator& os, const Asignatura& a) {
    os << a.codigo << " - " << a.nombre;
    return os;
  }