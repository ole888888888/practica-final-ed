/**
 * @file Estudiante.h
 * @brief Cabecera de la clase Estudiante.
 */
#ifndef ESTUDIANTE
#define ESTUDIANTE

#include <set>
#include "Asignatura.h"

class Estudiante {
  private:
    int id;
    std::string nombre;
    std::set<Asignatura> asignaturas;

    bool operator<(const Estudiante &otro) const;

  public:
    Estudiante();
    Estudiante(int id, const std::string& nombre);
    int getId() const;
    std::string getNombre() const;
};

#endif ESTUDIANTE
