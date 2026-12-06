/**
 * @file Estudiante.h
 * @brief Cabecera de la clase Estudiante.
 */

#ifndef ESTUDIANTE
#define ESTUDIANTE

#include <set>
#include <iostream>
#include "Asignatura.h"

class Estudiante
{
private:
  int id;
  std::string nombre;
  std::set<std::string> asignaturas;
  std::map<std::string, double> notas; // codigo asignatura -> nota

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
  Estudiante(int id, const std::string &nombre);

  /**
   * @brief Método de consulta del id del Estudiante
   * @return Devuelve el id del estudiante
   */
  int getId() const;

  /**
   * @brief Método de consulta del nombre del Estudiante
   * @return Devuelve el nombre del estudiante
   */
  std::string getNombre() const;

  bool estaMatriculado(const std::string& codigo) const;
  void matricular(const std::string& codigo);
  void desmatricular(const std::string& codigo);

  void registrarNota(const std::string& codigo, double nota);
  double getNota(const std::string& codigo) const;
  bool tieneNota(const std::string& codigo) const;
  double notaMedia() const;

  /**
  * @brief Operador menor para comparar 2 objetos 'Estudiante' por su 'id'
  * @param otro Referencia al objeto con el que se va a realizar la comparación
  * @return true si el id del objeto implícito es menor o false si es mayor
  */
  bool operator<(const Estudiante &otro) const;

  /**
   * @brief Escribe un estudiante en un flujo de salida.
   * Formato: id - nombre
   * @param os Flujo de salida en el que se escribe.
   * @param e Estudiante a escribir.
   * @return Referencia a os, para poder encadenar salidas.
   */
  friend std::ostream& operator<<(std::ostream& os, const Estudiante& e);
};

#endif