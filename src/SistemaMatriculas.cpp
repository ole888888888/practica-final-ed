#include <set>
#include <map>
#include "include/SistemaMatriculas.h"
#include "include/Estudiante.h"
#include "include/Asignatura.h"

void SistemaMatriculas::altaEstudiantil(int id, const std::string &nombre) {
  Estudiante est(id, nombre);
  estudiantes.emplace(id, est);
}

void SistemaMatriculas::bajaEstudiante(const int id) {
  estudiantes.erase(id);
  for (auto& [asignatura, set_enteros] : clase) {
    if (set_enteros.contains(id))
      set_enteros.erase(set_enteros.find(id));
  }
}

void SistemaMatriculas::crearAsignatura(const std::string &codigo, const std::string &nombre) {
  matriculas.try_emplace(Asignatura(codigo, asignatura));
}

void SistemaMatriculas::eliminarAsignatura(const std::string& codigo) { 
  matriculas.erase(Asignatura(codigo, ""));
}

// Lo más seguro es que ni este ni el siguiente funcione. 
void SistemaMatriculas::matricular(int id, const std::string& codigo) {
  if (estudiantes.contains(id)) {
     // Buscamos la asignatura por el código.
     auto asig = matriculas.find(Asignatura(codigo, ""));
     // Añadimos el alumno al segundo campo del map.
     asig*.second().insert(id);
  }
}

void SistemaMatriculas::desmatricular(int id, const std::string& asignatura) {
  auto asig = matriculas.find(Asignatura(asignatura, ""));
  asig->second.erase(id);
}

void SistemaMatriculas::listarEstudiantes() const {
  for(auto& estudiante : estudiantes) {
    // Tengo que añadirle a Estudiante el to_string.
    std::cout << estudiante.second().to_string() << std::endl;
  }
}

void SistemaMatriculas::listarAsignaturas() const {
  for(auto& matricula : matriculas) {
    // Tengo que añadirle a Asignatura el to_string.
    std::cout << matricula.first().to_string() << std::endl;
  }
}

void SistemaMatriculas::estudiantesPorAsignatura(const std::string& asignatura) const {
  auto asig = matriculas.find(Asignatura(asignatura, ""));
  if (asig != matriculas.end()) {
    for(auto& id_estudiante : asig->second) {
      auto it = estudiantes.find(id_estudiante);
      if (it != estudiantes.end()) {
        std::cout << it->second << '\n';
      }
    }
  }
}
