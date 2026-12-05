/**
 * @file Estudiante.cpp
 * @brief Definición de la clase Estudiante.
 */

#include <iostream>
#include "Estudiante.h"

// Implementamos el constructor por defecto
Estudiante::Estudiante() : id(0), nombre(""), asignaturas() {}

// Implementamos el constructor con dos parámetros
Estudiante::Estudiante(int id, const std::string &nombre) : id(id), nombre(nombre), asignaturas() {}

// Método de consulta del id
int Estudiante::getId() const {
    return id;
}

// Método de consulta del nombre
std::string Estudiante::getNombre() const {
    return nombre;
}

// Método para serializar la del objeto Estudiante
void Estudiante::mostrar() const {
    std::cout << "El estudiante " << id << " con nombre " << nombre << " tiene las siguientes asignaturas: " << std::endl;
    for (auto& asignatura : asignaturas) {
        std::cout << asignatura << " ";
    }
}

// Implementamos el método de la clase Estudiante para comparar dos objetos.
bool Estudiante::operator<(const Estudiante &otro) const {
    return id < otro.id;
}

std::ostream& operator<<(std::ostream& os, const Estudiante& e) {
    os << e.id << " - " << e.nombre;
    return os;
}