/**
 * @file Profesor.h
 * @brief Cabecera de la clase Profesor
 */

#ifndef PROFESOR
#define PROFESOR

#include <iostream>
#include <set>
#include <map>
#include "Tutoria.h"
#include "Fecha.h"

/**
 * @brief Clase que guarda la información de un profesor.
 */
class Profesor
{
	private:
		int id_profesor;
		std::string nombre;
		std::string departamento;
		std::set<std::string> asignaturas_impartidas;
		std::set<Tutoria> tutorias;

		// Método privado para ver si existe una cita de tutoría
		bool existeTutoria(const Fecha& fecha, int hora) const;

	public:
		
		/**
		 * @brief Constructor con 3 argumentos
		 * Inicializa el id, el nombre del profesor y el departamento al que pertenece.
		 */
		Profesor(int id, const std::string & nombre, const std::string & departamento);
		
		/**
		 * @brief Consulta el id del profesor.
		 */
		int getId() const;

		/**
		 * @brief Consulta el nombre del profesor.
		 */
		std::string getNombre() const;

		/**
		 * @brief Consulta el departamento del profesor.
		 */
		std::string getDepartamento() const;

		/**
		 * @brief Consulta el las asignaturas que imparte el profesor.
		 */
		int getNumAsignaturas() const;

		/**
		 * 
		 */
		bool imparteAsignatura(const std::string & codigo) const;

		/**
		 * @brief Añade una asignatura a las impartidas por el profesor.
		 * @param asignatura Asignatura a aniadir al set de asignaturas_impartidas.
		 */
		void anadirAsignatura(const std::string & codigo);

		/**
		 * @brief Elimina una asignatura de las impartidas por el profesor.
		 * @param asignatura Asignatura a eliminar del set de asignaturas_impartidas.
		 */
		void eliminarAsignatura(const std::string & codigo);

		/**
		 * @brief Registra una nueva tutoria del profesor.
		 * @param horario Horario de la tutoria a aniadir.
		 * @param ubicacion Ubicacion del despacho.
		 */
		void registrarTutoria(const Fecha& fecha, int hora, const std::string& despacho);

		/**
		 * @brief Elimina una tutoria del profesor.
		 * @param horario Es la clave de la tutoria a eliminar.
		 */
		void eliminarTutoria(const std::string & horario);

		/**
		 * @brief Cambia una tutoria ya establecida a otra fecha y añadiendo la nueva ubicación como valor.
		 * @param horario_antiguo Fecha del horario a buscar para cambiar la tutoría.
		 * @param horario_nuevo Fecha del horario para establecer la nueva tutoría.
		 * @param nueva_ubicacion Valor de la nueva fecha.
		 */
		void cambiarTutoria(const Fecha& fecha, int hora, const Fecha& nueva_fecha, int nueva_hora, const std::string& nuevo_despacho);

		/**
		 * @brief Mostramos el contenido del objeto 'Profesor' de una forma serializada.
		 */
		friend std::ostream& operator<<(std::ostream& os, const Profesor& p)
};

#endif
