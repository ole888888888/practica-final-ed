#include <map>
#include <set>
#include "Estudiante.h"
#include "Asignatura.h"

  map<int, Estudiante> estudiantes; // id -> estudiante
  map<Asignatura, set<int>> matriculas; // asignaturas -> estudiantes


  void altaEstudiante(int id, const string &nombre){
    estudiantes.insert({id, Estudiante(id, nombre)});
  }

  void bajaEstudiante(int id){
    estudiantes.erase(id);
  }

  void crearAsignatura(const string &nombre){
    Asignatura asignatura("", nombre);    
    
    matriculas.insert({asignatura, {}});
    }

  void eliminarAsignatura(const string& nombre);
  void matricular(int id, const string& asignatura);
  void desmatricular(int id, const string& asignatura);
  void listarEstudiantes() const;
  void listarAsignaturas() const;
  void estudiantesPorAsignatura(const string& asignatura) const;
