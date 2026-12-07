/**
 * @file Asignatura.cpp
 * @brief Definicion de la clase Asignatura.
 */

#include <iostream>
#include "include/Asignatura.h"
#include "include/Estudiante.h"
#include "include/Fecha.h"

// Los string se inicializan a "" por defecto.
Asignatura::Asignatura() : capacidad(0) {}

// Constructor con dos parametros
Asignatura::Asignatura(const std::string &codigo, const std::string &nombre, int capacidad) : codigo(codigo), nombre(nombre), capacidad(capacidad) {}

std::string Asignatura::getCodigo() const
{
  return codigo;
}

std::string Asignatura::getNombre() const
{
  return nombre;
}

int Asignatura::getCapacidad() const 
{
  return capacidad;
}

void Asignatura::programarExamen(const std::string &convocatoria, const Fecha &fecha)
{
  examenes.insert(std::make_pair(convocatoria, fecha));
}

void Asignatura::cambiarExamen(const std::string &convocatoria, const Fecha &nueva_fecha)
{
  std::map<std::string, Fecha>::iterator it = examenes.find(convocatoria);
  if (it != examenes.end())
    it->second = nueva_fecha;
}

void Asignatura::eliminarExamen(const std::string &convocatoria)
{
  examenes.erase(convocatoria);
}

bool Asignatura::tieneExamen(const std::string &convocatoria) const
{
  return examenes.count(convocatoria) > 0;
}

int Asignatura::getNumExamenes() const
{
  return examenes.size();
}

Fecha Asignatura::getFechaExamen(const std::string &convocatoria) const
{
  return examenes.at(convocatoria);
}

// Devuelve si una asignatura es menor a otra.
bool Asignatura::operator<(const Asignatura &otro) const
{
  return codigo < otro.codigo;
}

std::ostream &operator<<(std::ostream &os, const Asignatura &a)
{
  os << a.codigo << " - " << a.nombre;
  return os;
}