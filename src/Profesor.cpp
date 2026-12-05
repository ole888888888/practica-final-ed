/**
 * @file Profesor.cpp
 * @brief Definición de la clase Profesor.
 */

#include <iostream>
#include "Profesor.h"

// Método privado para saber si un profesor imparte una asignatura dado el nombre de la asignatura
bool Profesor::imparteAsignatura(const std::string & nombre) const{
    // Si count devuelve 1, es que la asignatura está en el set. Si devuelve 0, no está
    return asignaturas_impartidas.count(nombre) > 0;
}

// Método privado para ver si existe una cita de tutoría
bool Profesor::existeTutoria(const std::string & horario) const{
    // Si count devuelve 1, es que el horario está en el map. Si devuelve 0, no está
    return horas_tutoria.count(horario) > 0;
}

// Método privado para saber si existe un examen ya establecido
bool Profesor::existeExamen(const std::string & asignatura)
{
	return fechas_examen.count(asignatura) > 0;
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

int getNumero

// Métodos principales
void Profesor::anadirAsignatura(const std::string & asignatura){
    asignaturas_impartidas.emplace(asignatura);
    //Nota: Hacemos uso de emplace() frente a insert() por motivos de eficiencia
}

void Profesor::eliminarAsignatura(const std::string & asignatura){
    asignaturas_impartidas.erase(asignatura);
}

void Profesor::registrarTutoria(const std::string & horario, const std::string & ubicacion){
	horas_tutoria[horario] = ubicacion;
}

void Profesor::eliminarTutoria(const std::string & horario){
	horas_tutoria.erase(horario);
}

void Profesor::cambiarTutoria(const std::string& horario_antiguo, const std::string& horario_nuevo, const std::string& nueva_ubicacion){
	if (this.existeTutoria(horario_antiguo))
	{
		this.eliminarTutoria(horario_antiguo);
		this.registrarTutoria(horario_nuevo, nueva_ubicacion);
	}
}
void Profesor::programarExamen(const std::string & asignatura, const std::string & fecha){
	fechas_examen[asignatura] = fecha;
}

void Profesor::eliminarFechaExamen(const std::string & asignatura)
{
	fechas_examen.erase(asignatura);
}

void Profesor::cambiarFechaExamen(const std::string& asignatura, const std::string& nueva_fecha){
	if (this.existeExamen(asignatura))
	{
		this.eliminarFechaExamen(asignatura);
		this.programarExamen(asignatura, nueva_fecha);
	}		
}

// Mostramos la información completa
void Profesor::mostrar() const{

}




