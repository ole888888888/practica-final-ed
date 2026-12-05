#ifndef PROFESOR
#define PROFESOR
class Profesor
{
	private:
		int id_profesor;
		string nombre;
		string departamento;
		set<string> asignaturas_impartidas;
		map<string, string> horas_tutoria; // first: fecha (en formato toString) y second: el despacho. Ejemplo: ("15/12/2026", "Despacho 210")
		map<string, string> fechas_examen; // first : Asignatura, second: fecha en formato toString. Ejemplo: ("ED", "15/12/2026")
		
		// Método privado para saber si un profesor imparte una asignatura dado el nombre de la asignatura
		bool imparteAsignatura(const string & nombre) const;

		// Método privado para ver si existe una cita de tutoría
		bool existeTutoria(const string & horario) const;

	public:
		
		// Constructor con 3 parámetros
		Profesor(int id, const string & nombre, const string & departamento);
		
		// Getters
		int getId() const;
		string getNombre() const;
		string getDepartamento() const;

		// Métodos principales
		void anadirAsignatura(const string & asignatura);
		void eliminarAsignatura(const string & asignatura);
		void registrarTutoria(const string & horario, const string & ubicacion);
		void eliminarTutoria(const string & horario);
    void cambiarTutoria(const string& horario_antiguo, const string& horario_nuevo, const string& nueva_ubicacion);
		void programarExamen(const string & asignatura, const string & fecha);
    void cambiarFechaExamen(const string& asignatura, const string& nueva_fecha); 

		// Mostramos la información completa
		void mostrar() const;
};












#endif
