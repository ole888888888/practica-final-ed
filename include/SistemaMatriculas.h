/**
 * @file SistemaMatriculas.h
 * @brief Cabecera de la clase SistemaMatriculas.
 */

#ifndef SISTMAT
#define SISTMAT

#include <map>
#include <set>
#include <queue>
#include "Estudiante.h"
#include "Asignatura.h"

/**
 * @brief Sistema de gestión de matrículas.
 */
class SistemaMatriculas {
  private:
    std::map<int, Estudiante> estudiantes; // id -> estudiante
    std::map<Asignatura, std::set<int>> matriculas; // asignaturas -> estudiantes

    // Struct definido para las solicitudes de matrícula.
    struct Solicitud {
      int id; // Id del estudiante solicitante.
      double media; // Media del estudiante solicitante.

      // Definimos el operador para que se ordene correctamente en el priority_queue
      bool operator<(const Solicitud& otra) const {
        if (media != otra.media) return media < otra.media;
        return id > otra.id;
      }
    };

    typedef std::priority_queue<Solicitud> ColaSolicitudes; // Cada una de las asignaturas tendrá su cola.
    std::map<std::string, ColaSolicitudes> solicitudes; // codigo asignatura -> cola de solicitudes

    /**
     * @brief Admite solicitudes de la cola mientras queden plazas libres en la asignatura.
     * @param ita Asignatura (en matriculas) cuya cola se procesa.
     * @note Descarta solicitudes de estudiantes no existentes o ya matriculados.
     */
    void admitirEstudiantes(std::map<Asignatura, std::set<int>>::iterator& ita);

  public:
    /**
     * @brief Da de alta a un estudiante en el sistema.
     * @param id Identificador único del estudiante.
     * @param nombre Nombre del estudiante.
     * @note Si ya existe un estudiante con ese id, no se modifica nada.
     */
    void altaEstudiantil(int id, const std::string &nombre);

    /**
     * @brief Da de baja a un estudiante del sistema.
     * Lo elimina también de todas las asignaturas en las que estuviese matriculado.
     * @param id Identificador único del estudiante que queremos dar de baja.
     * Al dar de baja a un estudiante, se da de baja de todas sus asignaturas, en todas ellas se matricularán los siguientes de la cola.
     * @note Si no existe ningún estudiante con dicho id, no hace nada.
     */
    void bajaEstudiante(int id);
void SistemaMatriculas::matricular(int id, const std::string& codigo) {
  auto ite = estudiantes.find(id); // Iterador al estudiante con id.
  auto ita = matriculas.find(Asignatura(codigo, "", 0)); // Iterador 

  // Si no existe el estudiante o la asignatura no hacemos nada.
  if (ite == estudiantes.end() || ita == matriculas.end()) return;
  // Si está ya matriculado no hacemos nada.
  if (ite->second.estaMatriculado(codigo)) return; 

  // Si no se ha rebasado la capacidad.
  if (ita->second.size() < static_cast<size_t>(ita->first.getCapacidad())) {
    ita->second.insert(id); // Añadimos el alumno a la asignatura.
    ite->second.matricular(codigo); // Añadimos la asignatura al alumno.
  } else {
    // Si no hay espacio para matricularlo lo añadimos a las solicitutes.
    solicitudes[codigo].push({id, ite->second.notaMedia()});
  }
}

void SistemaMatriculas::desmatricular(int id, const std::string& codigo) {
  auto ite = estudiantes.find(id);
  auto ita = matriculas.find(Asignatura(codigo, "", 0));
  if (ite == estudiantes.end() || ita == matriculas.end()) return;

  ita->second.erase(id); // desmatriculamos de la asignatura.
  ite->second.desmatricular(codigo); // desmatriculamos al estudiante.
  admitirEstudiantes(ita); // Como hemos liberado una plaza podemos aceptar la siguiente solicitud.
}
    /**
     * @brief Crea una nueva asignatura en el sistema.
     * Esta asignatura no tendrá estudiantes.
     * @param codigo Codigo de la asignatura que queremos crear.
     * @param nombre Nombre de la asignatura que queremos crear.
     * @param capacidad Capacidad de la asignatura.
     * @note Si la asignatura que intentamos crear ya existe, no se hace nada.
     */
    void crearAsignatura(const std::string &codigo, const std::string &nombre, int capacidad);

    /**
     * @brief Elimina una asignatura del sistema.
     * @param codigo Codigo de la asignatura que queremos eliminar.
     * @note Si la asignatura no existe, no hace nada.
     */
    void eliminarAsignatura(const std::string& codigo);

    /**
     * @brief Matricula un estudiante en una asignatura.
     * @param id Id del estudiante que queremos matricular.
     * @param codigo Asignatura en la que queremos matricular al estudiante.
     * En caso de que la asignatura en la que se intenta matricular ya está llena, la solicitud pasa a la cola con prioridad.
     * @note Si no existe el alumno o la asignatura no hacemos nada.
     */
    void matricular(int id, const std::string& codigo);

    /**
     * @brief Desmatricula un estudiante de una asignatura.
     * @param id Id del estudiante que queremos desmatricular.
     * @param codigo Asignatura de la que queremos desmatricularlo.
     * Al desmatricular a un estudiante, se libera la plaza, y podemos llamar a admitirEstudiantes para admitir al siguente.
     * @note Si el alumno no estaba en esa asignatura no se hace nada.
     */
    void desmatricular(int id, const std::string& codigo);

    /**
     * @brief Comprobación de matricula.
     * @param id Id del estudiante que queremos comprobar.
     * @param codigo Código de la asignatura que queremos comprobar.
     * @return Devuelve si un estudiante está matriculado de una asignatura.
     */
    bool estaMatriculado(int id, const std::string& codigo) const;

    /**
     * @brief Registra una nueva nota a un estudiante en una asignatura.
     * @param id Id del estudiante al que le registramos la nota.
     * @param codigo Codigo de la asignatura en la que registramos la nota.
     * @param nota Nota que registramos.
     */
    void registrarNota(int id, const std::string& codigo, double nota);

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
