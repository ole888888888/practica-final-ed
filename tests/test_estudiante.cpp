// g++ -std=c++17 -I. tests/test_estudiante.cpp src/Estudiante.cpp -o tests/test_estudiante
#include <cassert>
#include <iostream>
#include "include/Estudiante.h"

int main() {
    Estudiante e1;
    Estudiante e2(101, "Ana");
    assert(e2.getId() == 101);
    assert(e2.getNombre() == "Ana");
    assert(e2.notaMedia() == 0.0);

    assert(!e2.estaMatriculado("ED"));
    e2.matricular("ED");
    e2.matricular("MP");
    assert(e2.estaMatriculado("ED"));
    assert(e2.estaMatriculado("MP"));

    assert(!e2.tieneNota("ED"));
    e2.registrarNota("ED", 8.0);
    e2.registrarNota("MP", 6.0);
    assert(e2.tieneNota("ED"));
    assert(e2.getNota("ED") == 8.0);
    assert(e2.notaMedia() == 7.0); // (8.0 + 6.0) / 2

    e2.desmatricular("ED");
    assert(!e2.estaMatriculado("ED"));
    assert(!e2.tieneNota("ED"));
    assert(e2.notaMedia() == 6.0);

    Estudiante e3(202, "Luis");
    assert(e2 < e3);
    assert(!(e3 < e2));

    std::cout << e2 << std::endl;

    std::cout << "Todos los tests pasaron correctamente.\n";
    return 0;
}