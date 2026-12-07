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

class Asignatura
{
private:
  std::string codigo;
  std::string nombre;
  std::map<std::string, Fecha> examenes; // convocatoria -> fecha

  int capacidad;

public:
  /**
   * @brief Constructor por defecto
   * Inicializa tanto el código como el nombre de la asignatura a un string vacío.
   */
  Asignatura();

  /**
   * @brief Constructor con parametros.
   * @param codigo Codigo de la asignatura, este es único, lo usaremos para ordenar las asignaturas.
   * @param nombre Nombre de la asignatura.
   * @param capacidad Número de estudiantes que se pueden matricular en la asignatura.
   */
  Asignatura(const std::string &codigo, const std::string &nombre, int capacidad);

  /**
   * @brief Consulta de código de asignatura.
   */
  std::string getCodigo() const;

  /**
   * @brief Consulta de nombre de asignatura.
   */
  std::string getNombre() const;

  /**
   * @brief Consulta la capacidad de la asignatura.
   */
  int getCapacidad() const;

  /**
   * @brief Programa un examen para una convocatoria.
   * @param convocatoria, Nombre de la convocatoria (clave del examen).
   * @param fecha Fecha en la que se celebra el examen.
   * @note Si ya existe un examen para esa convocatoria, no se modifica nada.
   * Para cambiar su fecha se debe usar cambiarExamen.
   */
  void programarExamen(const std::string &convocatoria, const Fecha &fecha);

  /**
   * @brief Cambia la fecha de un examen ya programado.
   * @param convocatoria Convocatoria cuyo examen queremos modificar.
   * @param nueva_fecha Nueva fecha del examen.
   * @note Si no existe un examen para esa convocatoria, no se hace nada.
   */
  void cambiarExamen(const std::string &convocatoria, const Fecha &nueva_fecha);

  /**
   * @brief Elimina el examen de una convocatoria.
   * @param convocatoria Convocatoria cuyo examen queremos eliminar.
   * @note Si no existe un examen para esa convocatoria, no se hace nada.
   */
  void eliminarExamen(const std::string &convocatoria);

  /**
   * @brief Consulta si hay un examen programado para una convocatoria.
   * @param convocatoria Convocatoria que queremos consultar.
   * @return true si existe un examen para esa convocatoria, false en caso contrario.
   */
  bool tieneExamen(const std::string &convocatoria) const;

  /**
   * @brief Consulta el número de exámenes programados.
   * @return Número de exámenes (uno por convocatoria) de la asignatura.
   */
  int getNumExamenes() const;

  /**
   * @brief Consulta la fecha del examen de una convocatoria.
   * @param convocatoria Convocatoria que queremos consultar.
   * @return Fecha del examen de esa convocatoria.
   * @pre Existe un examen para esa convocatoria (tieneExamen(convocatoria) es true).
   */
  Fecha getFechaExamen(const std::string &convocatoria) const;

  /**
   * @brief Operador de comparación.
   * La comparación se hace por el orden lexicográfico de los códigos de las asignaturas.
   * @param otro La otra asignatura con la que comparamos this.
   * @return true si this es menor que otro, false en caso contrario.
   */
  bool operator<(const Asignatura &otro) const;

  /**
   * @brief Escribe una asignatura en un flujo de salida.
   * Formato: codigo - nombre
   * @param os Flujo de salida en el que se escribe.
   * @param a Asignatura a escribir.
   * @return Referencia a os, para poder encadenar salidas.
   */
  friend std::ostream &operator<<(std::ostream &os, const Asignatura &a);
};

#endif
