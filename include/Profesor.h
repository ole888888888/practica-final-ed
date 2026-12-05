#ifndef PROFESOR
#define PROFESOR
#include <iostream>
#include <set>
#include <map>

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
		
		// Constructor con 3 parámetros
		Profesor(int id, const std::string & nombre, const std::string & departamento);
		
		// Getters
		int getId() const;
		std::string getNombre() const;
		std::string getDepartamento() const;
		int getTotalAsignaturas() const;

		// Métodos principales
		void anadirAsignatura(const std::string & asignatura);
		void eliminarAsignatura(const std::string & asignatura);
		void registrarTutoria(const std::string & horario, const std::string & ubicacion);
		void eliminarTutoria(const std::string & horario);
    	void cambiarTutoria(const std::string& horario_antiguo, const std::string& horario_nuevo, const std::string& nueva_ubicacion);
		void programarExamen(const std::string & asignatura, const std::string & fecha);
		void eliminarFechaExamen(const std::string & asignatura);
    	void cambiarFechaExamen(const std::string& asignatura, const std::string& nueva_fecha); 

		// Mostramos la información completa
		void mostrar() const;
};

#endif
