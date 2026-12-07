/**
 * @file main.cpp
 * @brief Programa principal
 */

#include <iostream>
#include "SistemaMatriculas.h"

int main()
{
    SistemaMatriculas sistema;
    int capacidad = 2; // Capacidad pequeña a propósito para probar la cola de espera.

    std::cout << "------------1. PRUEBA ALTA DE ESTUDIANTES---------------" << std::endl;
    std::string estudiante = ""; // Para el cin
    int num_estudiante = 1;      // Numero para poder controlar los estudiantes

    while (estudiante != "-1")
    {
        std::cout << "Introduce los estudiantes a matricular (-1 para parar): " << std::endl;
        std::cin >> estudiante;

        if (estudiante != "-1")
        {
            sistema.altaEstudiantil(num_estudiante, estudiante);
            ++num_estudiante;
        }
    }

    // Intentamos dar de alta un ID repetido (no debería hacer nada)
    sistema.altaEstudiantil(1, "Estudiante Repetido");
    // Si el estudiante 1 no ha cambiado de nombre en la lista de abajo, la prueba es correcta.

    sistema.listarEstudiantes();
    std::cout << std::endl;

    std::cout << "-----------2. PRUEBA CREACIÓN DE ASIGNATURAS------------" << std::endl;
    std::string asignatura = "";
    std::string codigo = "";

    while (true)
    { // Bucle infinito, saldremos con un break
        std::cout << "Introduce el nombre de la asignatura (-1 para parar): " << std::endl;
        // Limpiamos el buffer de entrada (espacios y Enters) con std::ws
        // para evitar que getline se coma el \n (Enter) que se queda "flotando"
        // en el buffer cuando usamos std::cin >>.
        std::getline(std::cin >> std::ws, asignatura);

        // Si escribe -1, salimos del bucle inmediatamente
        if (asignatura == "-1")
        {
            break;
        }

        std::cout << "Introduce el código de la asignatura: " << std::endl;
        std::getline(std::cin, codigo);

        sistema.crearAsignatura(codigo, asignatura, capacidad);
    }
    // Intentamos crear una asignatura con el código repetido (no debería hacer nada)
    sistema.crearAsignatura("ED", "Estructuras Duplicada", 50);
    // Nota: Asumimos que "ED" es el código de la primera.

    sistema.listarAsignaturas();
    std::cout << std::endl;

    std::cout << "----------3. PRUEBA MATRICULACIÓN, COLA DE ESPERA Y REGISTRO DE NOTAS---------" << std::endl;
    int id_a_matricular;
    std::string codigo_asignatura;
    double nota = 0.0;

    while (true)
    {
        std::cout << "A quién quieres matricular? (ID) (-1 para salir): ";
        std::cin >> id_a_matricular;

        if (id_a_matricular == -1)
        {
            break;
        }

        std::cout << "En qué asignatura? (Código): ";
        std::cin >> codigo_asignatura;

        sistema.matricular(id_a_matricular, codigo_asignatura);

        std::cout << "Nota a ponerle (-1 si no tiene nota): ";
        std::cin >> nota;

        if (nota != -1)
        {
            sistema.registrarNota(id_a_matricular, codigo_asignatura, nota);
        }

        // Comprobación método estaMatriculado
        if (sistema.estaMatriculado(id_a_matricular, codigo_asignatura))
        {
            std::cout << "El estudiante " << id_a_matricular << " ESTA matriculado en " << codigo_asignatura << std::endl;
        }
        else
        {
            std::cout << "El estudiante " << id_a_matricular << " NO esta matriculado en " << codigo_asignatura << std::endl;
        }
    }

    // Evitar imprimir si el usuario salió sin meter ninguna asignatura (buffer vacío)
    if (!codigo_asignatura.empty())
    {
        std::cout << "Estudiantes de la asignatura con código: " << codigo_asignatura << std::endl;
        sistema.estudiantesPorAsignatura(codigo_asignatura);
        std::cout << std::endl;
    }

    std::cout << "----------5. PRUEBA DE ESTADÍSTICAS-----------" << std::endl;
    std::string codigo_stats;

    std::cout << "Introduce el código de la asignatura para ver sus estadísticas: ";
    std::cin >> codigo_stats;

    SistemaMatriculas::EstadisticasAsignatura stats = sistema.estadisticas(codigo_stats);

    std::cout << "Estadisticas de la asignatura con código " << codigo_stats << ":" << std::endl;
    std::cout << "Matriculados: " << stats.matriculados << std::endl;
    std::cout << "Con nota: " << stats.conNota << std::endl;
    std::cout << "Media: " << stats.media << std::endl;
    std::cout << "Maxima: " << stats.maxima << std::endl;
    std::cout << "Minima: " << stats.minima << std::endl;
    std::cout << "Aprobados: " << stats.aprobados << std::endl
              << std::endl;

    std::cout << "------------5.1 PRUEBA CONSULTAR INFORMACIÓN INEXISTENTE-----------" << std::endl;
    std::cout << "Consultando estadísticas de una asignatura que NO existe ('FANTASMA'):" << std::endl;
    SistemaMatriculas::EstadisticasAsignatura stats_fake = sistema.estadisticas("FANTASMA");
    std::cout << "Matriculados (debería ser 0): " << stats_fake.matriculados << std::endl;
    std::cout << "Media (debería ser 0): " << stats_fake.media << std::endl
              << std::endl;

    std::cout << "----------6. PRUEBA DESMATRICULACIÓN Y ADMISIÓN DE LA COLA---------" << std::endl;
    int id_a_desmatricular;
    std::string codigo_desmatricular;

    std::cout << "Introduce el ID del estudiante a desmatricular: ";
    std::cin >> id_a_desmatricular;

    std::cout << "Introduce el código de la asignatura: ";
    std::cin >> codigo_desmatricular;

    sistema.desmatricular(id_a_desmatricular, codigo_desmatricular);

    std::cout << "Tras desmatricular al estudiante " << id_a_desmatricular
              << ", estudiantes en la asignatura " << codigo_desmatricular << ":" << std::endl;

    // Comprobamos quién ha entrado de la cola
    sistema.estudiantesPorAsignatura(codigo_desmatricular);
    std::cout << std::endl;

    std::cout << "-----------7. PRUEBA BAJA DE ESTUDIANTE---------" << std::endl;
    int id_baja;
    std::string codigo_baja;

    std::cout << "Introduce el ID del estudiante a dar de baja: ";
    std::cin >> id_baja;
    std::cout << "En qué asignatura quieres comprobar quién ha entrado de la cola? (Código): ";
    std::cin >> codigo_baja;

    sistema.bajaEstudiante(id_baja);

    std::cout << "Tras dar de baja al estudiante " << id_baja << ", estudiantes en " << codigo_baja << ":" << std::endl;
    sistema.estudiantesPorAsignatura(codigo_baja);
    std::cout << std::endl;

    std::cout << "-----------8. PRUEBA DE ELIMINAR ASIGNATURA------------" << std::endl;
    std::string codigo_eliminar;

    std::cout << "Introduce el código de la asignatura a eliminar: ";
    std::cin >> codigo_eliminar;

    sistema.eliminarAsignatura(codigo_eliminar);
    std::cout << "Asignaturas restantes en el sistema tras eliminar " << codigo_eliminar << ":" << std::endl;
    sistema.listarAsignaturas();
    std::cout << std::endl;

    std::cout << "------------9. PRUEBA DE EXÁMENES--------------" << std::endl;
    std::string cod_examen;

    std::cout << "Introduce el código de la asignatura para programar exámenes: ";
    std::cin >> cod_examen;

    Asignatura miAsignatura(cod_examen, "Examen", 30);

    Fecha fecha1(15, 6, 2024); // 15 de junio de 2024
    Fecha fecha2(10, 7, 2024); // 10 de julio de 2024

    miAsignatura.programarExamen("Junio", fecha1);
    miAsignatura.programarExamen("Julio", fecha2);

    std::cout << "Examenes programados para " << miAsignatura.getNombre() << ":" << std::endl;
    std::cout << "Total de examenes: " << miAsignatura.getNumExamenes() << std::endl;

    std::cout << "Examen de Junio: " << miAsignatura.getFechaExamen("Junio") << std::endl;
    std::cout << "Examen de Julio: " << miAsignatura.getFechaExamen("Julio") << std::endl;

    std::cout << "------------10. PRUEBA TOTAL EXÁMENES--------------" << std::endl;
    std::cout << "Total de examenes en el sistema: " << sistema.totalExamenes() << std::endl;

    return 0;
}