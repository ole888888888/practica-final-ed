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
 * @class SistemaMatriculas
 * @brief Sistema de gestión de matrículas.
 * Guarda los estudiantes, las asignaturas con sus matriculados y, para cada asignatura,
 * una cola de solicitudes con prioridad (por nota media) para cuando esté llena una asignatura.
 */
class SistemaMatriculas {
  private:
    std::map<int, Estudiante> estudiantes; ///< Estudiantes del sistema (id -> estudiante)
    std::map<Asignatura, std::set<int>> matriculas; ///< Matriculados de cada asignatura (asignaturas -> estudiantes)

    /**
     * @struct Solicitud
     * @brief Solicitud de matrícula de un estudiante en una asignatura llena.
     * Se ordena por nota media (mayor prioridad a mayor media) y en caso de empate, por menor id.
     */
    struct Solicitud {
      int id; ///< Id del estudiante solicitante.
      double media; ///< Media del estudiante solicitante.

      // Definimos el operador para que se ordene correctamente en el priority_queue
      /**
       * @brief Operador de comparación para ordenar el priority_queue.
       * @param otra La otra solicitud con la que comparamos el objeto implicito.
       * @return true si this tiene menos prioridad que otra, false en caso contrario.
       * @note Complejidad: o(1).
       */
      bool operator<(const Solicitud& otra) const {
        if (media != otra.media) return media < otra.media;
        return id > otra.id;
      }
    };

    typedef std::priority_queue<Solicitud> ColaSolicitudes; ///< Cola de solicitudes de una cierta asignatura.
    std::map<std::string, ColaSolicitudes> solicitudes; ///< Solicitudes pendientes (codigo asignatura -> cola de solicitudes).

    /**
     * @brief Admite solicitudes de la cola mientras queden plazas libres en la asignatura.
     * @param ita Asignatura (en matriculas) cuya cola se procesa.
     * @pre ita es un iterador válido (distinto de end).
     * @note Descarta solicitudes de estudiantes no existentes o ya matriculados.
     * Complejidad: O(n) Siendo n el número de solicitudes procesadas.
     */
    void admitirEstudiantes(std::map<Asignatura, std::set<int>>::iterator& ita);

  public:
    /**
     * @brief Da de alta a un estudiante en el sistema.
     * @param id Identificador único del estudiante.
     * @param nombre Nombre del estudiante.
     * @note Si ya existe un estudiante con ese id, no se modifica nada.
     * Complejidad: O(log n).
     */
    void altaEstudiantil(int id, const std::string &nombre);

    /**
     * @brief Da de baja a un estudiante del sistema.
     * Lo elimina también de todas las asignaturas en las que estuviese matriculado.
     * @param id Identificador único del estudiante que queremos dar de baja.
     * Al dar de baja a un estudiante, se da de baja de todas sus asignaturas, en todas ellas se matricularán los siguientes de la cola.
     * @note Si no existe ningún estudiante con dicho id, no hace nada.
     * Complejidad: O(n) Siendo n el número de asignaturas en las que está matriculado.
     */
    void bajaEstudiante(int id);

    /**
     * @brief Crea una nueva asignatura en el sistema.
     * Esta asignatura no tendrá estudiantes.
     * @param codigo Codigo de la asignatura que queremos crear.
     * @param nombre Nombre de la asignatura que queremos crear.
     * @param capacidad Capacidad de la asignatura.
     * @note Si la asignatura que intentamos crear ya existe, no se hace nada.
     * Complejidad: O(log n).
     */
    void crearAsignatura(const std::string &codigo, const std::string &nombre, int capacidad);

    /**
     * @brief Elimina una asignatura del sistema.
     * @param codigo Codigo de la asignatura que queremos eliminar.
     * @note Si la asignatura no existe, no hace nada.
     * @Complejidad: O(log n).
     */
    void eliminarAsignatura(const std::string& codigo);

    /**
     * @brief Matricula un estudiante en una asignatura.
     * @param id Id del estudiante que queremos matricular.
     * @param codigo Asignatura en la que queremos matricular al estudiante.
     * En caso de que la asignatura en la que se intenta matricular ya está llena, la solicitud pasa a la cola con prioridad.
     * @note Si no existe el alumno o la asignatura no hacemos nada.
     * Complejidad: O(log n).
     */
    void matricular(int id, const std::string& codigo);

    /**
     * @brief Desmatricula un estudiante de una asignatura.
     * @param id Id del estudiante que queremos desmatricular.
     * @param codigo Asignatura de la que queremos desmatricularlo.
     * Al desmatricular a un estudiante, se libera la plaza, y podemos llamar a admitirEstudiantes para admitir al siguente.
     * @note Si el alumno no estaba en esa asignatura no se hace nada.
     * Complejidad: O(log n).
     */
    void desmatricular(int id, const std::string& codigo);

    /**
     * @brief Comprobación de matricula.
     * @param id Id del estudiante que queremos comprobar.
     * @param codigo Código de la asignatura que queremos comprobar.
     * @return Devuelve si un estudiante está matriculado de una asignatura.
     * @note O(log n).
     */
    bool estaMatriculado(int id, const std::string& codigo) const;

    /**
     * @brief Registra una nueva nota a un estudiante en una asignatura.
     * @param id Id del estudiante al que le registramos la nota.
     * @param codigo Codigo de la asignatura en la que registramos la nota.
     * @param nota Nota que registramos.
     * @note O(log n).
     */
    void registrarNota(int id, const std::string& codigo, double nota);

    /**
     * @brief Lista todos los estudiantes que hay en el sistema.
     * @note Complejidad: O(n^2) Esto se debe a que lista todos los estudiantes y sus asignaturas.
     */
    void listarEstudiantes() const;

    /**
     * @brief Lista todas las asignaturas que hay en el sistema.
     * @note Complejidad: O(n) Siendo n el número de asignaturas.
     */
    void listarAsignaturas() const;

    /**
     * @brief Lista los estudiantes que hay en una asignatura concreta.
     * @param asignatura Asignatura de la que queremos listar los estudiantes.
     * @note Si la asignatura no existe no se hace nada.
     * Complejidad: O(n).
     */
    void estudiantesPorAsignatura(const std::string& asignatura) const;

    /**
     * @struct EstadisticasAsignatura.
     * @brief Resumen estadístico de las notas de una asignatura.
     * Las estadísticas se calculan solo sobre los estudiantes que tienen nota.
     */
    struct EstadisticasAsignatura {
      int matriculados; ///< Estudiantes matriculados en la asignatura.
      int conNota;      ///< De ellos, cuántos tienen nota registrada.
      double media;     ///< Nota media (0.0 si conNota es 0).
      double maxima;    ///< Nota máxima (0.0 si conNota es 0).
      double minima;    ///< Nota mínima (0.0 si conNota es 0).
      int aprobados;    ///< Estudiantes con nota >= 5.0.
    };

    /**
     * @brief Calcula las estadísticas de notas de una asignatura.
     * @param codigo Código de la asignatura.
     * @return Las estadísticas, o todo a 0 si la asignatura no existe.
     * @note Complejidad: O(n) Siendo n el número de estudiantes matriculados en esa asignatura.
     */
    EstadisticasAsignatura estadisticas(const std::string& codigo) const;

    /**
     * @brief Cuenta los exámenes de todas las asignaturas del sistema.
     * @return Suma de los exámenes de todas las asignaturas.
     * @note Complejidad: O(m).
     */
    int totalExamenes() const;
};

#endif
