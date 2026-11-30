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

  /**
   * @brief Operador menor para comparar 2 objetos 'Estudiante' por su 'id'
   * @param otro Referencia al objeto con el que se va a realizar la comparación
   * @return true si el id del objeto implícito es menor o false si es mayor
   */
  bool operator<(const Estudiante &otro) const;

  public:
    Estudiante();
    Estudiante(int id, const std::string& nombre);
    int getId() const;
    std::string getNombre() const;
};

#endif ESTUDIANTE
