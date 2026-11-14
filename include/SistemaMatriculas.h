/**
 * @file SistemaMatriculas.h
 * @brief Cabecera de la clase SistemaMatriculas.
 */

#include <map>
#include <set>
#include "Estudiante.h"
#include "Asignatura.h"

class SistemaMatriculas {
  private:
    map<int, Estudiante> estudiantes; // id -> estudiante
    map<Asignatura, set<int>> matriculas; // asignaturas -> estudiantes

  public:
    void altaEstudiantil(int id, const string &nombre);
    void bajaEstudiante(int id);
    void crearAsignatura(const string &nombre);
    void eliminarAsignatura(const string& nombre);
    void matricular(int id, const string& asignatura);
    void desmatricular(int id, const string& asignatura);
    void listarEstudiantes() const;
    void listarAsignaturas() const;
    void estudiantesPorAsignatura(const string& asignatura) const;
};
