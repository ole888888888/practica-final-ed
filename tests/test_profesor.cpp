// g++ -std=c++17 -I. tests/test_profesor.cpp src/Profesor.cpp src/Tutoria.cpp src/Fecha.cpp -o tests/test_profesor
#include <cassert>
#include <iostream>
#include "include/Profesor.h"

int main() {
    Profesor p(1, "Carlos Ruiz", "DECSAI");
    assert(p.getId() == 1);
    assert(p.getNombre() == "Carlos Ruiz");
    assert(p.getDepartamento() == "DECSAI");
    assert(p.getNumAsignaturas() == 0);

    assert(!p.imparteAsignatura("ED"));
    p.anadirAsignatura("ED");
    p.anadirAsignatura("ALG");
    p.anadirAsignatura("ED"); // Duplicada
    assert(p.getNumAsignaturas() == 2);
    assert(p.imparteAsignatura("ED"));
    assert(p.imparteAsignatura("ALG"));

    p.eliminarAsignatura("ED");
    assert(p.getNumAsignaturas() == 1);
    assert(!p.imparteAsignatura("ED"));
    
    Fecha f1(10, 12, 2026);
    Fecha f2(12, 12, 2026);
    Tutoria t1(f1, 10, "Despacho 24");
    Tutoria t2(f2, 16, "Despacho 24");
    
    p.registrarTutoria(t1);
    p.cambiarTutoria(t1, t2);
    p.eliminarTutoria(t2);

    std::cout << p << "\n";

    std::cout << "Todos los tests de Profesor pasaron correctamente.\n";
    return 0;
}