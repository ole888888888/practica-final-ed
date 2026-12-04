/**
 * @file SistemaMatriculas.cpp
 * @brief Definiciones de la clase SistemaMatriculas
 */

#include <set>
#include <map>
#include <iostream>
#include "include/SistemaMatriculas.h"
#include "include/Estudiante.h"
#include "include/Asignatura.h"

void SistemaMatriculas::altaEstudiantil(int id, const std::string &nombre) {
  Estudiante est(id, nombre);
  estudiantes.emplace(id, est);
}

void SistemaMatriculas::bajaEstudiante(int id) {
  estudiantes.erase(id);
  for (auto& [asignatura, ids] : matriculas) {
    ids.erase(id); // erase solo borra si lo encuentra.
  }
}

void SistemaMatriculas::crearAsignatura(const std::string &codigo, const std::string &nombre) {
  // Usamos el try_emplace para que solo se inserte si no encuentra ese código de asignatura en el map.
  matriculas.try_emplace(Asignatura(codigo, nombre));
}

void SistemaMatriculas::eliminarAsignatura(const std::string& codigo) { 
  // Puesto que estamos comparando las asignaturas por código se puede borrar así.
  matriculas.erase(Asignatura(codigo, ""));
}

void SistemaMatriculas::matricular(int id, const std::string& codigo) {
  // Solo lo matriculamos si ya existe el alumno.
  if (estudiantes.contains(id)) {
     // Buscamos la asignatura en la que queremos matricularlo por el código.
     map<int, Estudiante>::iterator asig = matriculas.find(Asignatura(codigo, ""));
     // Añadimos el alumno al segundo campo del map (el set de int).
     if (asig != matriculas.end())
      asig->second.insert(id);
  }
}

void SistemaMatriculas::desmatricular(int id, const std::string& asignatura) {
  // Buscamos la asignatura de la que queremos desmatricularlo.
  map<int,Estudiante>::iterator asig = matriculas.find(Asignatura(asignatura, ""));
  // Eliminamos el id del alumno de la lista de enteros.
  if (asig != matriculas.end())
    asig->second.erase(id);
}

void SistemaMatriculas::listarEstudiantes() const {
  for(auto& estudiante : estudiantes) {
    // Hay que añadirle a Estudiante el operator<<
    std::cout << estudiante.second << std::endl;
  }
}

void SistemaMatriculas::listarAsignaturas() const {
  for(auto& matricula : matriculas) {
    // Hay que añadirle a Asignatura el operator<<
    std::cout << matricula.first << std::endl;
  }
}

void SistemaMatriculas::estudiantesPorAsignatura(const std::string& asignatura) const {
  // Buscamos la asignatura que vamos a listar.
  auto asig = matriculas.find(Asignatura(asignatura, ""));
  // Si existe listamos los estudiantes.
  if (asig != matriculas.end()) {
    // Iteramos sobre los elementos del set de ids.
    for(int id_estudiante : asig->second) {
      // Tenemos que encontrarlo entre los estudiantes.
      auto it = estudiantes.find(id_estudiante);
      if (it != estudiantes.end()) {
        std::cout << it->second << '\n';
      }
    }
  }
}
