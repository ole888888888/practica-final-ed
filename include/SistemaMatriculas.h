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

/**
 * @brief Sistema de gestión de matrículas.
 */
class SistemaMatriculas {
  private:
    std::map<int, Estudiante> estudiantes; // id -> estudiante
    std::map<Asignatura, std::set<int>> matriculas; // asignaturas -> estudiantes

  public:
    /**
     * @brief Da de alta a un estudiante en el sistema.
     * @param id Identificador único del estudiante.
     * @param nomber Nombre del estudiante.
     * @note Si ya existe un estudiante con ese id, no se modifica nada.
     */
    void altaEstudiantil(int id, const std::string &nombre);

    /**
     * @brief Da de baja a un estudiante del sistema.
     * Lo elimina también de todas las asignaturas en las que estuviese matriculado.
     * @param id Identificador único del estudiante que queremos dar de baja.
     * @note Si no existe ningún estudiante con dicho id, no hace nada.
     */
    void bajaEstudiante(int id);

    /**
     * @brief Crea una nueva asignatura en el sistema.
     * Esta asignatura no tendrá estudiantes.
     * @param codigo Codigo de la asignatura que queremos crear.
     * @param nombre Nombre de la asignatura que queremos crear.
     * @note Si la asignatura que intentamos crear ya existe, no se hace nada.
     */
    void crearAsignatura(const std::string &codigo, const std::string &nombre);

    /**
     * @brief Elimina una asignatura del sistema.
     * @param codigo Codigo de la asignatura que queremos eliminar.
     * @note Si la asignatura no existe, no hace nada.
     */
    void eliminarAsignatura(const std::string& codigo);

    /**
     * @brief Matricula un estudiante en una asignatura.
     * @param id Id del estudiante que queremos matricular.
     * @param asignatura Asignatura en la que queremos 
     * @note Si no existe el alumno o la asignatura no hacemos nada.
     */
    void matricular(int id, const std::string& asignatura);

    /**
     * @brief Desmatricula un estudiante de una asignatura.
     * @param id Id del estudiante que queremos desmatricular.
     * @param asignatura Asignatura de la que queremos desmatricularlo.
     * @note Si el alumno no estaba en esa asignatura no se hace nada.
     */
    void desmatricular(int id, const std::string& asignatura);

    /**
     * @brief Lista todos los estudiantes que hay en el sistema.
     */
    void listarEstudiantes() const;

    /**
     * @brief Lista todas las asignaturas que hay en el sistema.
     */
    void listarAsignaturas() const;

    /**
     * @brief Lista los estudiantes que hay en una asignatura concreta.
     * @param asignatura Asignatura de la que queremos listar los estudiantes.
     * @note Si la asignatura no existe no se hace nada.
     */
    void estudiantesPorAsignatura(const std::string& asignatura) const;
};

#endif
