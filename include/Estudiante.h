/**
 * @file Estudiante.h
 * @brief Cabecera de la clase Estudiante.
 */

#include <set>
#include "Asignatura.h"

class Estudiante {
  private:
    int id;
    string nombre;
    set<Asignatura> asignaturas;

    bool operator<(const Estudiante &otro) const;

  public:
    Estudiante();
    Estudiante(int id, const string& nombre);
    int getId() const;
    string getNombre() const;
};
