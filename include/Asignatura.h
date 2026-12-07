/**
 * @file Asignatura.h
 * @brief Cabecera de la clase Asignatura
 */

#ifndef ASIGNATURA
#define ASIGNATURA

#include <iostream>
#include <map>
#include <string>
#include "Estudiante.h"
#include "Fecha.h"

/**
 * @class Asignatura
 * @brief Representa a una asignatura con su código, nombre, capacidad y exámenes.
 * Cada asignatura se identifica por un código único, y puede guardar como máximo un examen por convocatoria. 
 * Podría usarse con un unordered_map en vez de un map,
 * sin embargo puesto que no esperamos tener muchos exámenes por asignatura, los tiempos logarítmicos son suficientes.
 */
class Asignatura
{
private:
  std::string codigo;                    ///< Código único de la asignatura (clave única).
  std::string nombre;                    ///< Nombre de la asignatura.
  std::map<std::string, Fecha> examenes; ///< Exámenes: convocatoria -> fecha. 
  int capacidad;                         ///< Máximo de estudiantes matriculables.

public:
  /**
   * @brief Constructor por defecto
   * Inicializa tanto el código como el nombre de la asignatura a un string vacío y la capacidad a cero.
   */
  Asignatura();

  /**
   * @brief Constructor con parametros.
   * @param codigo Codigo de la asignatura, este es único, lo usaremos para ordenar las asignaturas.
   * @param nombre Nombre de la asignatura.
   * @param capacidad Número de estudiantes que se pueden matricular en la asignatura.
   * @pre capacidad >= 0
   * @note De ser la capacidad menor que 0 se pone a 0.
   */
  Asignatura(const std::string &codigo, const std::string &nombre, int capacidad);

  /**
   * @brief Consulta de código de asignatura.
   * @return Código de la asignatura.
   * @note Complejidad: O(log n).
   */
  std::string getCodigo() const;

  /**
   * @brief Consulta de nombre de asignatura.
   * @return Nombre de la asignatura.
   * @note Complejidad: O(log n).
   */
  std::string getNombre() const;

  /**
   * @brief Consulta la capacidad de la asignatura.
   * @return Capacidad de la asignatura.
   * @note Complejidad: O(log n).
   */
  int getCapacidad() const;

  /**
   * @brief Programa un examen para una convocatoria.
   * @param convocatoria Nombre de la convocatoria (clave del examen).
   * @param fecha Fecha en la que se celebra el examen.
   * @note Si ya existe un examen para esa convocatoria, no se modifica nada.
   * Complejidad: O(log n).
   * Para cambiar su fecha se debe usar cambiarExamen.
   */
  void programarExamen(const std::string &convocatoria, const Fecha &fecha);

  /**
   * @brief Cambia la fecha de un examen ya programado.
   * @param convocatoria Convocatoria cuyo examen queremos modificar.
   * @param nueva_fecha Nueva fecha del examen.
   * @note Si no existe un examen para esa convocatoria, no se hace nada.
   * Complejidad: O(log n).
   */
  void cambiarExamen(const std::string &convocatoria, const Fecha &nueva_fecha);

  /**
   * @brief Elimina el examen de una convocatoria.
   * @param convocatoria Convocatoria cuyo examen queremos eliminar.
   * @note Si no existe un examen para esa convocatoria, no se hace nada.
   * Complejidad: O(log n).
   */
  void eliminarExamen(const std::string &convocatoria);

  /**
   * @brief Consulta si hay un examen programado para una convocatoria.
   * @param convocatoria Convocatoria que queremos consultar.
   * @return true si existe un examen para esa convocatoria, false en caso contrario.
   * @note Complejidad: O(log n).
   */
  bool tieneExamen(const std::string &convocatoria) const;

  /**
   * @brief Consulta el número de exámenes programados.
   * @return Número de exámenes (uno por convocatoria) de la asignatura.
   * @note Complejidad: O(log n).
   */
  int getNumExamenes() const;

  /**
   * @brief Consulta la fecha del examen de una convocatoria.
   * @param convocatoria Convocatoria que queremos consultar.
   * @return Fecha del examen de esa convocatoria.
   * @pre Existe un examen para esa convocatoria (tieneExamen(convocatoria) es true).
   * @note Complejidad: O(log n).
   */
  Fecha getFechaExamen(const std::string &convocatoria) const;

  /**
   * @brief Operador de comparación.
   * La comparación se hace por el orden lexicográfico de los códigos de las asignaturas.
   * @param otro La otra asignatura con la que comparamos this.
   * @return true si this es menor que otro, false en caso contrario.
   * @note Complejidad: O(log n).
   */
  bool operator<(const Asignatura &otro) const;

  /**
   * @brief Escribe una asignatura en un flujo de salida.
   * Formato: codigo - nombre
   * @param os Flujo de salida en el que se escribe.
   * @param a Asignatura a escribir.
   * @return Referencia a os, para poder encadenar salidas.
   * @note Complejidad: O(log n).
   */
  friend std::ostream &operator<<(std::ostream &os, const Asignatura &a);
};

#endif