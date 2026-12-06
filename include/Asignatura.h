/**
 * @file Asignatura.h
 * @brief Cabecera de la clase Asignatura
 */

#ifndef ASIGNATURA
#define ASIGNATURA

#include <iostream>
#include <map>
#include "include/Fecha.h"

/**
 * @brief Clase que guarda la información de una asignatura.
 */
class Asignatura {
  private:
    std::string codigo;
    std::string nombre;
    std::map<std::string, Fecha> examenes; // convocatoria -> fecha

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
    Asignatura(const std::string& codigo, const std::string& nombre);

    /**
     * @brief Consulta de código de asignatura.
     */
    std::string getCodigo() const;

    /**
     * @brief Consulta de nombre de asignatura.
     */
    std::string getNombre() const;

    // Métodos de exámenes.

    void programarExamen(const std::string& convocatoria, const Fecha& fecha);
    void cambiarExamen(const std::string& convocatoria, const Fecha& nueva_fecha);
    void eliminarExamen(const std::string& convocatoria);

    bool tieneExamen(const std::string& convocatoria) const; // No sé si a lo mejor es mejor que haga esto por fecha.
    int getNumExamenes() const;

    Fecha getFechaExamen(const std::string& convocatoria) const;

    /**
     * @brief Operador de comparación.
     * La comparación se hace por el orden lexicográfico de los códigos de las asignaturas.
     * @param otro La otra asignatura con la que comparamos this.
     * @return true si this es menor que otro, false en caso contrario.
     */
    bool operator<(const Asignatura& otro) const;

    /**
     * @brief Escribe una asignatura en un flujo de salida.
     * Formato: codigo - nombre
     * @param os Flujo de salida en el que se escribe.
     * @param a Asignatura a escribir.
     * @return Referencia a os, para poder encadenar salidas.
     */
    friend std::ostream& operator<<(std::ostream& os, const Asignatura& a);
};

#endif
