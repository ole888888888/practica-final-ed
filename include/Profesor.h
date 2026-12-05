/**
 * @file Profesor.h
 * @brief Cabecera de la clase Profesor
 */

#ifndef PROFESOR
#define PROFESOR

#include <iostream>
#include <set>
#include <map>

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
		std::map<std::string, std::string> horas_tutoria; // first: fecha (en formato toString) y second: el despacho. Ejemplo: ("15/12/2026", "Despacho 210")
		std::map<std::string, std::string> fechas_examen; // first : Asignatura, second: fecha en formato toString. Ejemplo: ("ED", "15/12/2026")
		
		// Método privado para saber si un profesor imparte una asignatura dado el nombre de la asignatura
		bool imparteAsignatura(const std::string & nombre) const;

		// Método privado para ver si existe una cita de tutoría
		bool existeTutoria(const std::string & horario) const;

		// Método para saber si existe una fecha de examen ya establecida
		bool existeExamen(const std::string & asignatura) const;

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
		int getTotalAsignaturas() const;

		/**
		 * @brief Aniade una asignatura a las impartidas por el profesor.
		 * @param asignatura Asignatura a aniadir al set de asignaturas_impartidas.
		 */
		void anadirAsignatura(const std::string & asignatura);

		/**
		 * @brief Elimina una asignatura de las impartidas por el profesor.
		 * @param asignatura Asignatura a eliminar del set de asignaturas_impartidas.
		 */
		void eliminarAsignatura(const std::string & asignatura);

		/**
		 * @brief Registra una nueva tutoria del profesor.
		 * @param horario Horario de la tutoria a aniadir.
		 * @param ubicacion Ubicacion del despacho.
		 */
		void registrarTutoria(const std::string & horario, const std::string & ubicacion);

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
    	void cambiarTutoria(const std::string& horario_antiguo, const std::string& horario_nuevo, const std::string& nueva_ubicacion);

		/**
		 * @brief Establece un nuevo examen dada la asignatura como clave y la fecha como valor.
		 * @param asignatura Asignatura la cual actúa como clave.
		 * @param fecha Valor de la clave 'asignatura'.
		 */
		void programarExamen(const std::string & asignatura, const std::string & fecha);

		/**
		 * @brief Eliminamos la fecha de un examen que ya estaba establecido
		 * @param asignatura Asignatura que buscamos en las claves para eliminar la fecha de examen.
		 */
		void eliminarFechaExamen(const std::string & asignatura);

		/**
		 * @brief Cambia una fecha de examen ya establecida a otra fecha
		 * @param asignatura La asignatura de la que se quiere cambiar la fecha.
		 * @param nueva_fecha La fecha a la que se quiere cambiar el examen.
		 */
    	void cambiarFechaExamen(const std::string& asignatura, const std::string& nueva_fecha); 

		/**
		 * @brief Mostramos el contenido del objeto 'Profesor' de una forma serializada.
		 */
		void mostrar() const;
};

#endif
