/**
 * @file Asignatura.h
 * @brief Cabecera de la clase Asignatura
 */

#include "Estudiante.h"

class Asignatura {
  private:
    string codigo;
    string nombre;
    // Set que guarda cuantos estudiantes tiene matriculados una asignatura
    set<Estudiante> estudiantes;

  public:
    Asignatura();
    Asignatura(const string& codigo, const string& nombre);
    bool operator<(const Asignatura& otro) const;
};
