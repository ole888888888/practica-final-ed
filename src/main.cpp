/**
 * @file main.cpp
 * @brief Programa principal
 */

#include <iostream>
#include "include/SistemaMatriculas.h"

int main() {
    SistemaMatriculas sistema;
    int capacidad = 2; // Capacidad pequeña a propósito para probar la cola de espera.

    std::cout << "------------1. PRUEBA ALTA DE ESTUDIANTES---------------" << std::endl;
    sistema.altaEstudiantil(1, "Ana");
    sistema.altaEstudiantil(2, "Luis");
    sistema.altaEstudiantil(3, "María");
    sistema.altaEstudiantil(4, "Carlos");
    sistema.altaEstudiantil(5, "Eva");
    
    // Intentamos dar de alta un ID repetido (no debería hacer nada)
    sistema.altaEstudiantil(1, "Ana Repetida"); 
    
    sistema.listarEstudiantes();

    std::cout << "-----------2. PRUEBA CREACIÓN DE ASIGNATURAS------------" << std::endl;
    sistema.crearAsignatura("ED", "Estructuras de Datos", capacidad);
    sistema.crearAsignatura("MP", "Metodología de la Programación", capacidad);
    
    // Intentamos crear una asignatura con el código repetido (no debería hacer nada)
    sistema.crearAsignatura("ED", "Estructuras Duplicada", 50);
    
    sistema.listarAsignaturas();

    std::cout << "----------3. PRUEBA MATRICULACIÓN Y COLA DE ESPERA---------" << std::endl;
    sistema.matricular(1, "ED"); // Ana entra (1/2)
    sistema.matricular(2, "ED"); // Luis entra (2/2)
    sistema.matricular(3, "ED"); // María se queda en cola (llena)
    sistema.matricular(4, "ED"); // Carlos se queda en cola (llena)
    
    // Matriculamos en la otra asignatura
    sistema.matricular(5, "MP"); // Eva entra en Metodología de la Programación

    // Comprobación del método estaMatriculado
    std::cout << "Ana matriculada en Estructuras? ";
    if (sistema.estaMatriculado(1, "ED")) {
        std::cout << "Si" << std::endl;
    } else {
        std::cout << "No" << std::endl;
    }

    std::cout << "Maria matriculada en Estructuras? ";
    if (sistema.estaMatriculado(3, "ED")) {
        std::cout << "Si" << std::endl;
    } else {
        std::cout << "No" << std::endl;
    }
    
    std::cout << "Estudiantes en Estructuras de Datos (Deberian ser Ana y Luis):" << std::endl;
    sistema.estudiantesPorAsignatura("ED");
    std::cout << std::endl;

    std::cout << "----------4. PRUEBA REGISTRO DE NOTAS---------" << std::endl;
    sistema.registrarNota(1, "ED", 8.5); // Nota para Ana
    sistema.registrarNota(2, "ED", 4.0); // Nota para Luis
    // Intentamos ponerle nota a María, que está en cola (no debería hacer nada)
    sistema.registrarNota(3, "ED", 10.0);
    std::cout << "Notas registradas correctamente." << std::endl;


    std::cout << "----------5. PRUEBA DE ESTADÍSTICAS-----------" << std::endl;
    SistemaMatriculas::EstadisticasAsignatura stats = sistema.estadisticas("ED");
    std::cout << "Estadisticas de Estructuras de Datos:" << std::endl;
    std::cout << "Matriculados: " << stats.matriculados << std::endl;
    std::cout << "Con nota: " << stats.conNota << std::endl;
    std::cout << "Media: " << stats.media << std::endl;
    std::cout << "Maxima: " << stats.maxima << std::endl;
    std::cout << "Minima: " << stats.minima << std::endl;
    std::cout << "Aprobados: " << stats.aprobados << std::endl << std::endl;


    std::cout << "----------6. PRUEB DESMATRICULACIÓN Y ADMISIÓN DE LA COLA---------" << std::endl;
    // Desmatriculamos a Luis (se libera una plaza). 
    // María (que estaba primera en la cola) debería entrar automáticamente.
    sistema.desmatricular(2, "ED");
    
    std::cout << "Tras desmatricular a Luis, estudiantes en Estructuras (Deberian ser Ana y Maria):" << std::endl;
    sistema.estudiantesPorAsignatura("ED");

    std::cout << "-----------7. PRUEBA BAJA DE ESTUDIANTE---------" << std::endl;
    // Damos de baja a Ana. Esto debería quitarla de la asignatura 1.
    // Carlos (que estaba en cola) debería ocupar su plaza.
    sistema.bajaEstudiante(1);
    
    std::cout << "Tras dar de baja a Ana, estudiantes en Estructuras (Deberian ser Maria y Carlos):" << std::endl;
    sistema.estudiantesPorAsignatura("ED");

    std::cout << "-------------8. PRUEBA DE ELIMINAR ASIGNATURA------------" << std::endl;
    // Eliminamos Metodología. Eva ya no debería estar asociada a ella.
    sistema.eliminarAsignatura("MP");
    std::cout << "Asignaturas tras eliminar la 2:" << std::endl;
    sistema.listarAsignaturas();

    std::cout << "------------9. PRUEBA TOTAL EXÁMENES--------------" << std::endl;
    std::cout << "Total de examenes en el sistema: " << sistema.totalExamenes() << std::endl;

    return 0;
}