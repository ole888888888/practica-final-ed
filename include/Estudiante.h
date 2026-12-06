/**
 * @file Estudiante.h
 * @brief Cabecera de la clase Estudiante.
 */

#ifndef ESTUDIANTE
#define ESTUDIANTE

#include <unordered_set>
#include <unordered_map>
#include <iostream>
#include "Asignatura.h"

class Estudiante
{
private:
  int id;
  std::string nombre;
  // Puesto que no tenemos ningún interés en mantenerlas ordenadas podemos usar unordered_set/map.
  // Las búsquedas en estas estrucuturas de datos es O(1).
  std::unordered_set<std::string> asignaturas;
  std::unordered_map<std::string, double> notas; // codigo asignatura -> nota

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

  /**
   * @brief Consulta si el estudiante está matriculado en una asignatura.
   * @param codigo Código de la asignatura.
   * @return true si el estudiante está matriculado en la asignatura, false en caso contrario.
   */
  bool estaMatriculado(const std::string& codigo) const;

  /**
   * @brief Matricula al estudiante en una asignatura.
   * Si el estudiante ya estaba matriculado en ella, no hace nada.
   * @param codigo Código de la asignatura en la que se matricula.
   */
  void matricular(const std::string& codigo);

  /**
   * @brief Desmatricula al estudiante de una asignatura.
   * Si tenía una nota registrada para esa asignatura, también se elimina.
   * Si el estudiante no estaba matriculado, no hace nada.
   * @param codigo Código de la asignatura de la que se desmatricula.
   */
  void desmatricular(const std::string& codigo);

  /**
   * @brief Registra la nota del estudiante en una asignatura.
   * Si ya había una nota para esa asignatura, se sustituye por la nueva.
   * @param codigo Código de la asignatura.
   * @param nota Nota obtenida, entre 0 y 10.
   * @pre El estudiante está matriculado en la asignatura (estaMatriculado(codigo) es true).
   */
  void registrarNota(const std::string& codigo, double nota);

  /**
   * @brief Consulta la nota del estudiante en una asignatura.
   * @param codigo Código de la asignatura.
   * @return La nota del estudiante en la asignatura, en caso de que no tenga nota devuelve -1.0.
   * @pre El estudiante tiene nota en esa asignatura (tieneNota(codigo) es true).
   */
  double getNota(const std::string& codigo) const;

  /**
   * @brief Consulta si el estudiante tiene nota registrada en una asignatura.
   * @param codigo Código de la asignatura.
   * @return true si hay una nota registrada para la asignatura, false en caso contrario.
   */
  bool tieneNota(const std::string& codigo) const;

  /**
   * @brief Calcula la nota media del estudiante.
   * La media se calcula sobre las asignaturas que tienen nota registrada.
   * @return La nota media, o 0.0 si el estudiante no tiene ninguna nota.
   */
  double notaMedia() const;

  /**
  * @brief Operador menor para comparar 2 objetos 'Estudiante' por su 'id'
  * @param otro Referencia al objeto con el que se va a realizar la comparación
  * @return true si el id del objeto implícito es menor o false si es mayor
  */
  bool operator<(const Estudiante &otro) const;

  /**
   * @brief Escribe un estudiante en un flujo de salida.
   * Formato: id - nombre [codigos de asignatura]
   * @param os Flujo de salida en el que se escribe.
   * @param e Estudiante a escribir.
   * @return Referencia a os, para poder encadenar salidas.
   */
  friend std::ostream& operator<<(std::ostream& os, const Estudiante& e);
};

#endif