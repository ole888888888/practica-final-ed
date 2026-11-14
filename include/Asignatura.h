/**
 * @file Asignatura.h
 * @brief Cabecera de la clase Asignatura
 */

#include "Estudiante.h"

class Asignatura {
  private:
    string codigo;
    string nombre;

  public:
    Asignatura();
    Asignatura(const string& codigo, const string& nombre);
    bool operator<(const Asignatura& otro) const;
};
