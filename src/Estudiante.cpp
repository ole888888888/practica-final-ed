/**
 * @file Estudiante.h
 * @brief Cabecera de la clase Estudiante.
 */

#include <set>
#include "Asignatura.h"

class Estudiante
{
private:
  int id;
  string nombre;
  set<Asignatura> asignaturas;

  /**
   * @brief Operador menor para comparar 2 objetos 'Estudiante' por su 'id'
   * @param otro Referencia al objeto con el que se va a realizar la comparación
   * @return true si el id del objeto implícito es menor o false si es mayor
   */
  bool operator<(const Estudiante &otro) const;

public:
  /**
   * @brief Constructor por defecto de la clase Estudiante
   * Inicializa un estudiante con valores por defecto
   */
  Estudiante();
  /**
   * @brief Constructor con parámetros de la clase Estudiante
   * @param id Identificador, el cual es único, que se asignará al estudiante
   * @param nombre Nombre que se le asignará al estudiante
   */
  Estudiante(int id, const string &nombre);

  /**
   * @brief Método de consulta del id del Estudiante
   * @return Devuelve el id del estudiante
   */
  int getId() const;

  /**
   * @brief Método de consulta del nombre del Estudiante
   * @return Devuelve el nombre del estudiante
   */
  string getNombre() const;

  /**
   *@brief Método para mostrar la salida serializada
   */
  void mostrar() const;
};
