/**
 * @file SistemaMatriculas.cpp
 * @brief Definiciones de la clase SistemaMatriculas
 */

#include <set>
#include <map>
#include <iostream>
#include "SistemaMatriculas.h"
#include "Estudiante.h"
#include "Asignatura.h"

void SistemaMatriculas::altaEstudiantil(int id, const std::string &nombre)
{
  Estudiante est(id, nombre);
  estudiantes.emplace(id, est);
}

void SistemaMatriculas::bajaEstudiante(int id)
{
  if (estudiantes.erase(id) == 0)
    return;

  for (auto ita = matriculas.begin(); ita != matriculas.end(); ita++)
  {
    if (ita->second.erase(id) > 0) // erase solo borra si lo encuentra.
      admitirEstudiantes(ita);     // Si liberamos alguna plaza admitimos al siguiente estudiante.
  }
}

void SistemaMatriculas::crearAsignatura(const std::string &codigo, const std::string &nombre, int capacidad)
{
  // Usamos el try_emplace para que solo se inserte si no encuentra ese código de asignatura en el map.
  matriculas.try_emplace(Asignatura(codigo, nombre, capacidad));
}

void SistemaMatriculas::eliminarAsignatura(const std::string &codigo)
{
  // Puesto que estamos comparando las asignaturas por código se puede borrar así.
  matriculas.erase(Asignatura(codigo, "", 0));
  // Hay que eliminar también las solicitudes.
  solicitudes.erase(codigo);
}

void SistemaMatriculas::admitirEstudiantes(std::map<Asignatura, std::set<int>>::iterator &ita)
{
  const std::string codigo = ita->first.getCodigo(); // Leemos el código de la asignatura.
  const int capacidad = ita->first.getCapacidad();
  ColaSolicitudes &cola = solicitudes[codigo]; // Leemos la cola del map solicitudes.

  while (!cola.empty() && ita->second.size() < static_cast<size_t>(capacidad))
  {
    Solicitud s = cola.top();
    cola.pop();
    auto ite = estudiantes.find(s.id);
    if (ite != estudiantes.end() && !ite->second.estaMatriculado(codigo))
    {
      ita->second.insert(s.id);
      ite->second.matricular(codigo);
    }
  }
}

void SistemaMatriculas::matricular(int id, const std::string &codigo)
{
  auto ite = estudiantes.find(id);                       // Iterador al estudiante con id.
  auto ita = matriculas.find(Asignatura(codigo, "", 0)); // Iterador

  // Si no existe el estudiante o la asignatura no hacemos nada.
  if (ite == estudiantes.end() || ita == matriculas.end())
    return;
  // Si está ya matriculado no hacemos nada.
  if (ite->second.estaMatriculado(codigo))
    return;

  // Si no se ha rebasado la capacidad.
  if (ita->second.size() < static_cast<size_t>(ita->first.getCapacidad()))
  {
    ita->second.insert(id);         // Añadimos el alumno a la asignatura.
    ite->second.matricular(codigo); // Añadimos la asignatura al alumno.
  }
  else
  {
    // Si no hay espacio para matricularlo lo añadimos a las solicitutes.
    solicitudes[codigo].push({id, ite->second.notaMedia()});
  }
}

void SistemaMatriculas::desmatricular(int id, const std::string &codigo)
{
  auto ite = estudiantes.find(id);
  auto ita = matriculas.find(Asignatura(codigo, "", 0));
  if (ite == estudiantes.end() || ita == matriculas.end())
    return;

  ita->second.erase(id);             // desmatriculamos de la asignatura.
  ite->second.desmatricular(codigo); // desmatriculamos al estudiante.
  admitirEstudiantes(ita);           // Como hemos liberado una plaza podemos aceptar la siguiente solicitud.
}

bool SistemaMatriculas::estaMatriculado(int id, const std::string &codigo) const
{
  auto ita = matriculas.find(Asignatura(codigo, "", 0));
  return ita != matriculas.end() && ita->second.count(id) > 0;
}

void SistemaMatriculas::registrarNota(int id, const std::string &codigo, double nota)
{
  auto ite = estudiantes.find(id);
  if (ite == estudiantes.end())
    return; // Si no está el estudiante entre los dados de alta para.
  if (!ite->second.estaMatriculado(codigo))
    return;                                // Comprobamos que está matriculado.
  ite->second.registrarNota(codigo, nota); // Registramos la nota en el alumno.
}

void SistemaMatriculas::listarEstudiantes() const
{
  for (auto &estudiante : estudiantes)
  {
    std::cout << estudiante.second << std::endl;
  }
}

void SistemaMatriculas::listarAsignaturas() const
{
  for (auto &matricula : matriculas)
  {
    std::cout << matricula.first << std::endl;
  }
}

void SistemaMatriculas::estudiantesPorAsignatura(const std::string &asignatura) const
{
  // Buscamos la asignatura que vamos a listar.
  auto asig = matriculas.find(Asignatura(asignatura, "", 0));
  // Si existe listamos los estudiantes.
  if (asig != matriculas.end())
  {
    // Iteramos sobre los elementos del set de ids.
    for (int id_estudiante : asig->second)
    {
      // Tenemos que encontrarlo entre los estudiantes.
      auto it = estudiantes.find(id_estudiante);
      if (it != estudiantes.end())
      {
        std::cout << it->second << '\n';
      }
    }
  }
}

SistemaMatriculas::EstadisticasAsignatura SistemaMatriculas::estadisticas(const std::string &codigo) const
{
  EstadisticasAsignatura r = {0, 0, 0.0, 0.0, 0.0, 0};

  auto ita = matriculas.find(Asignatura(codigo, "", 0));
  if (ita == matriculas.end())
    return r;

  r.matriculados = ita->second.size(); // Número de matriculados en la asignatura.
  double suma = 0.0;

  for (int id : ita->second)
  {
    const Estudiante &e = estudiantes.at(id); // Buscamos el estudiante con el id.

    if (e.tieneNota(codigo))
    {                               // Solo continuamos si el estudiante tiene una nota en esa asignatura.
      double n = e.getNota(codigo); // Guardamos la nota.
      if (r.conNota == 0 || n > r.maxima)
        r.maxima = n; // Si es la mayor lo ponemos.
      if (r.conNota == 0 || n < r.minima)
        r.minima = n; // Si es la menor lo ponemos.
      if (n >= 5.0)
        ++r.aprobados; // Si está aprobado lo sumamos.
      suma += n;       // Sumamos la nota para calcular la media luego.
      ++r.conNota;
    }
  }

  if (r.conNota > 0)
    r.media = suma / r.conNota; // Evitamos división por cero.
  return r;
}

int SistemaMatriculas::totalExamenes() const
{
  int total = 0;
  for (const auto &par : matriculas)
    total += par.first.getNumExamenes(); // Sumamos los exámenes de todas las asignaturas.
  return total;
}