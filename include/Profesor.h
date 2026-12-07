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

/**
 * @class Profesor
 * @brief Define a un profesor con un id único y una serie de datos asociados.
 * Un profesor tiene un nombre, departamento, asignaturas y tutorías.
 */
class Profesor
{
	private:
		int id_profesor;									    ///< Id único del profesor.
		std::string nombre;										///< Nombre del profesor.
		std::string departamento;								///< Departamento del profesor.
		std::unordered_set<std::string> asignaturas_impartidas; ///< Asignaturas que imparte el profesor (sus codigos).
		// Nos interesa guardar las tutorias en un set para tenerlas ordenadas por fecha.
		std::set<Tutoria> tutorias;								///< Tutorías que tiene citadas el profesor.

		/**
		 * @brief Comprueba si existe una tutoría a cierta hora.
		 * @param tutoria Tutoria con la que se busca, la igualdad se hace por fecha y hora.
		 * @return true si existe una tutoría en ese momento, false en caso contrario.
		 * @note Complejidad: O(log n).
		 */
		bool existeTutoria(const Tutoria &tutoria) const;

	public:
		
		/**
		 * @brief Constructor con 3 argumentos
		 * Inicializa el id, el nombre del profesor y el departamento al que pertenece.
		 */
		Profesor(int id, const std::string & nombre, const std::string & departamento);
		
		/**
		 * @brief Consulta el id del profesor.
		 * @return Entero que corresponde al id del profesor.
		 * @note Complejidad: O(1).
		 */
		int getId() const;

		/**
		 * @brief Consulta el nombre del profesor.
		 * @return Nombre del profesor como string.
		 * @note Complejidad: O(1).
		 */
		std::string getNombre() const;

		/**
		 * @brief Consulta el departamento del profesor.
		 * @return Departamento del profesor como string.
		 * @note Complejidad: O(1).
		 */
		std::string getDepartamento() const;

		/**
		 * @brief Consulta el las asignaturas que imparte el profesor.
		 * @return Número de asignaturas que imparte el profesor en forma de entero.
		 * @note Complejidad: O(1).
		 */
		int getNumAsignaturas() const;

		/**
		 * @brief Consulta si un profesor imparte una cierta asignatura.
		 * @param codigo Código de la asignatura que tenemos que comprobar.
		 * @return true en caso de que el profesor imparta la asignatura, false en caso contrario.
		 * @note Complejidad: O(log n).
		 */
		bool imparteAsignatura(const std::string & codigo) const;

		/**
		 * @brief Añade una asignatura a las impartidas por el profesor.
		 * @param asignatura Asignatura a aniadir al set de asignaturas_impartidas.
		 * @note En caso de que ya imparta la asignatura no hace nada.
		 * Complejidad: O(log n).
		 */
		void anadirAsignatura(const std::string & codigo);

		/**
		 * @brief Elimina una asignatura de las impartidas por el profesor.
		 * @param codigo Codigo de la asignatura a eliminar del set de asignaturas_impartidas.
		 * @note En caso de que no imparta la asignatura no hace nada.
		 * Complejidad: O(log n).
		 */
		void eliminarAsignatura(const std::string & codigo);

		/**
		 * @brief Registra una nueva tutoria del profesor.
		 * Solo se insertará si la tutoría que intentamos insertar no está a una hora ya reservada.
		 * Esto es porque las tutorías se comparan por fecha y hora.
		 * @param tutoria Tutoria a registrar.
		 * @note Complejidad: O(log n).
		 */
		void registrarTutoria(const Tutoria &tutoria);

		/**
		 * @brief Elimina una tutoria del profesor.
		 * @param tutoria Es la Tutoria a eliminar.
		 * @note En caso de que no exista la tutoría no hace nada.
		 * Complejidad: O(log n).
		 */
		void eliminarTutoria(const Tutoria &tutoria);

		/**
		 * @brief Cambia una tutoria ya establecida por otra.
		 * Solo se cambiará en caso de que la nueva hora no se haya reservado.
		 * @param vieja_tutoria Tutoria que se quiere cambiar.
		 * @param horario_nuevo Tutoria por la que se quiere cambiar.
		 * @note Complejidad: O(log n).
		 */
		void cambiarTutoria(const Tutoria &vieja_tutoria, const Tutoria &nueva_tutoria);

		/**
		 * @brief Mostramos el contenido del objeto 'Profesor' de forma serializada.
		 * @note Complejidad: O(1).
		 */
		friend std::ostream& operator<<(std::ostream& os, const Profesor& p);
};

#endif
