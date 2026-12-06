/**
 * @file Profesor.cpp
 * @brief Definición de la clase Profesor.
 */

#include <iostream>
#include "include/Profesor.h"
#include "include/Tutoria.h"
#include "include/fecha.h"

// Método privado para ver si existe una cita de tutoría
bool Profesor::existeTutoria(const Fecha& fecha, int hora) const {
    // Si count devuelve 1, es que el horario está en el map. Si devuelve 0, no está
    return horas_tutoria.count(Tutoria(fecha, hora, "")) > 0;
}

// Constructor con 3 parámetros
Profesor::Profesor(int id, const std::string & nombre, const std::string & departamento) : id_profesor(id), nombre(nombre), departamento(departamento){}
		
// Getters
int Profesor::getId() const{
    return id_profesor; 
}

std::string Profesor::getNombre() const{
    return nombre;
}

std::string Profesor::getDepartamento() const{
    return departamento;
}

// Métodos de asignaturas.
int Profesor::getNumAsignaturas() const {
	return asignaturas_impartidas.size();
}

bool Profesor::imparteAsignatura(const std::string & codigo) const{
    // Si count devuelve 1, es que la asignatura está en el set. Si devuelve 0, no está
    return asignaturas_impartidas.count(codigo) > 0;
}

void Profesor::anadirAsignatura(const std::string & codigo){
    asignaturas_impartidas.emplace(codigo);
    //Nota: Hacemos uso de emplace() frente a insert() por motivos de eficiencia
}

void Profesor::eliminarAsignatura(const std::string & codigo){
    asignaturas_impartidas.erase(asignatura);
}

// Métodos de tutorías.
void Profesor::registrarTutoria(const Fecha& fecha, int hora, const std::string & despacho){
	tutorias.insert(Tutoria(fecha, hora, despacho))
}

void Profesor::eliminarTutoria(const Fecha& fecha, int hora){
	horas_tutoria.erase(Tutoria(fecha, hora, ""));
}

void Profesor::cambiarTutoria(const Fecha& fecha, int hora, const Fecha& nueva_fecha, int nueva_hora, const std::string& nuevo_despacho){
	if (existeTutoria(fecha, hora))
	{
		// Solo podemos cambiar la tutoría si no está ya cogida la hora.
		if (!existeTutoria(nueva_fecha, nueva_hora)) {		
			eliminarTutoria(fecha, hora);
			registrarTutoria(nueva_fecha, nueva_hora, nuevo_despacho);
		}
	}
}

// Mostramos la información completa
std::ostream& operator<<(std::ostream& os, const Profesor& p) {
    os << "Profesor " << p.id_profesor << ": " << p.nombre
       << " (" << p.departamento << ")\n";

    os << "Asignaturas: ";
    for (const std::string& codigo : p.asignaturas_impartidas)
        os << codigo << " ";
    os << "\n";

    os << "Tutorias:\n";
    for (const auto& par : p.horas_tutoria)
        os << "  " << par.first << " -> " << par.second << "\n";

    return os;
}