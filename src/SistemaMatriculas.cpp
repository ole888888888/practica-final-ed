#include <set>
#include <map>
#include "include/SistemaMatriculas.h"
#include "include/Estudiante.h"
#include "include/Asignatura.h"

void SistemaMatriculas::altaEstudiantil(int id, const std::string &nombre) {
  estudiantes.emplace(id, nombre);
}

void SistemaMatriculas::bajaEstudiante(int id) {
  estudiantes.
}

void SistemaMatriculas::crearAsignatura(const std::string &nombre) {

}

void SistemaMatriculas::eliminarAsignatura(const std::string& nombre) {

}

void SistemaMatriculas::matricular(int id, const std::string& Asignatura) {

}

void SistemaMatriculas::desmatricular(int id, const std::string& asignatura) {

}

void SistemaMatriculas::listarEstudiantes() const {

}

void SistemaMatriculas::listarAsignaturas() const {

}

void SistemaMatriculas::estudiantesPorAsignatura(const std::string& asignatura) const {

}
