/**
 * @file SistemaMatriculas.h
 * @brief Cabecera de la clase SistemaMatriculas.
 */

#ifndef SISTMAT
#define SISTMAT

#include <map>
#include <set>
#include "Estudiante.h"
#include "Asignatura.h"

class SistemaMatriculas {
  private:
    std::map<int, Estudiante> estudiantes; // id -> estudiante
    std::map<Asignatura, std::set<int>> matriculas; // asignaturas -> estudiantes

  public:
    void altaEstudiantil(int id, const std::string &nombre);
    void bajaEstudiante(int id);
    void crearAsignatura(const std::string &codigo, const std::string &nombre);
    void eliminarAsignatura(const std::string& nombre);
    void matricular(int id, const std::string& asignatura);
    void desmatricular(int id, const std::string& asignatura);
    void listarEstudiantes() const;
    void listarAsignaturas() const;
    void estudiantesPorAsignatura(const std::string& asignatura) const;
};

#endif
