/**
 * @file Asignatura.cpp
 * @brief Definicion de la clase Asignatura.
 */

#include <iostream>
#include "Asignatura.h"
#include "Estudiante.h"
#include "Fecha.h"

// Los string se inicializan a "" por defecto.
Asignatura::Asignatura() : solicitudes(menorPrioridad) {}

// Constructor con dos parametros
Asignatura::Asignatura(const std::string &codigo, const std::string &nombre) : codigo(codigo), nombre(nombre), solicitudes(menorPrioridad) {}

std::string Asignatura::getCodigo() const
{
  return codigo;
}

std::string Asignatura::getNombre() const
{
  return nombre;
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

// Método que devuelve si un Estudiante tiene menor prioridad que otro (en el .cpp no se pone el static)
bool Asignatura::menorPrioridad(const Estudiante &a, const Estudiante &b)
{
  if (a.notaMedia() != b.notaMedia())
  {
    return a.notaMedia() < b.notaMedia();
  }

  return a.getId() > b.getId();
}

// Metemos a un Estudiante que solicita la plaza en la cola
void Asignatura::solicitarMatricula(const Estudiante &e)
{
  solicitudes.push(e);
}

// Método para admitir los estudiantes de la asignatura
std::vector<Estudiante> Asignatura::admitirEstudiantes(int plazas)
{
  std::vector<Estudiante> admitidos;

  // La lógica es la siguiente: añadimos el Estudiante con mayor nota media,
  // le asignamos el código de la asignatura, lo añadimos al vector de admitidos
  // que vamos a devolver y eliminamos al estudiante de la cola con prioridad, 
  // es decir de las solicitudes.
  while (!solicitudes.empty() && plazas > 0)
  {
    Estudiante e = solicitudes.top();
    solicitudes.pop();
    e.matricular(codigo);
    admitidos.push_back(e);
    plazas--;
  }

  return admitidos;
}

// Método de consulta que devuelve el número total de solicitudes
int Asignatura::getNumSolicitudes() const
{
  return solicitudes.size();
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