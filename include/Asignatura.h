/**
 * @file Asignatura.h
 * @brief Cabecera de la clase Asignatura
 */

#ifndef ASIGNATURA
#define ASIGNATURA

#include <iostream>
#include <queue>
#include <map>
#include <string>
#include "include/Fecha.h"

class Asignatura
{
private:
  std::string codigo;
  std::string nombre;
  std::map<std::string, Fecha> examenes; // convocatoria -> fecha

  /**
   * @brief Compara la prioridad para la cola de solicitudes
   * @return true si a tiene menos prioridad que b (menor nota media; a igual media, mayor id)
   */
  static bool menorPrioridad(const Estudiante & a, const Estudiante & b);
                                                          //Un puntero a función que decide el orden
  std::priority_queue<Estudiante, std::vector<Estudiante>, bool (*)(const Estudiante &, const Estudiante &)> solicitudes;
  //Nota: Priority_queue no permite recorrer los elementos (no tiene iteradores). Solo se accede al top().
  //Por esta razón hemos decidido implementar las solicitudes así, ya que se revisarán por orden de preferencia.
public:
  /**
   * @brief Constructor por defecto
   * Inicializa tanto el código como el nombre de la asignatura a un string vacío.
   */
  Asignatura(); // No estoy seguro de si nos conviene dejar este constructor.

  /**
   * @brief Constructor con parametros.
   * @param codigo Codigo de la asignatura, este es único, lo usaremos para ordenar las asignaturas.
   * @param nombre Nombre de la asignatura.
   */
  Asignatura(const std::string &codigo, const std::string &nombre);

  /**
   * @brief Consulta de código de asignatura.
   */
  std::string getCodigo() const;

  /**
   * @brief Consulta de nombre de asignatura.
   */
  std::string getNombre() const;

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
   * @brief Añade un estudiante a la cola de solicitudes de matrícula.
   * @param e Estudiante que ha solicitado matricularse.
   */
  void solicitarMatricula(const Estudiante &e);

  /**
   * @brief Admite estudiantes de la cola por mayor nota media primero.
   * @param plazas Número máximo de estudiantes a admitir.
   * @return Vector con los estudiantes admitidos en orden de prioridad.
   */
  std::vector<Estudiante> admitirEstudiantes(int plazas);

  /**
   * @brief Consulta el número de solicitudes pendientes.
   * @return Número de estudiantes en la cola.
   */
  int getNumSolicitudes() const;

  /**
   * @brief Operador de comparación.
   * La comparación se hace por el orden lexicográfico de los códigos de las asignaturas.
   * @param otro La otra asignatura con la que comparamos this.
   * @return true si this es menor que otro, false en caso contrario.
   */
  bool
  operator<(const Asignatura &otro) const;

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
