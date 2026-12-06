/**
 * @file Profesor.h
 * @brief Cabecera de la clase Profesor
 */

#ifndef PROFESOR
#define PROFESOR

#include <iostream>
#include <set>
#include <unordered_set>
#include "Tutoria.h"
#include "Fecha.h"

class Profesor
{
	private:
		int id_profesor;
		std::string nombre;
		std::string departamento;
		std::unordered_set<std::string> asignaturas_impartidas;
		// Nos interesa guardar las tutorias en un set para tenerlas ordenadas por fecha.
		std::set<Tutoria> tutorias;

		// Método privado para ver si existe una cita de tutoría
		bool existeTutoria(const Tutoria &tutoria) const;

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
		 * @param codigo Codigo de la asignatura a eliminar del set de asignaturas_impartidas.
		 */
		void eliminarAsignatura(const std::string & codigo);

		/**
		 * @brief Registra una nueva tutoria del profesor.
		 * @param tutoria Tutoria a registrar.
		 */
		void registrarTutoria(const Tutoria &tutoria);

		/**
		 * @brief Elimina una tutoria del profesor.
		 * @param tutoria Es la Tutoria a eliminar.
		 */
		void eliminarTutoria(const Tutoria &tutoria);

		/**
		 * @brief Cambia una tutoria ya establecida por otra.
		 * @param vieja_tutoria Tutoria que se quiere cambiar.
		 * @param horario_nuevo Tutoria por la que se quiere cambiar.
		 */
		void cambiarTutoria(const Tutoria &vieja_tutoria, const Tutoria &nueva_tutoria);

		/**
		 * @brief Mostramos el contenido del objeto 'Profesor' de forma serializada.
		 */
		friend std::ostream& operator<<(std::ostream& os, const Profesor& p);
};

#endif
