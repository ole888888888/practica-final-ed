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

// Implementamos el método de la clase Estudiante para comparar dos objetos.
bool Estudiante::operator<(const Estudiante &otro) const {
    return id < otro.id;
}

std::ostream& operator<<(std::ostream& os, const Estudiante& e) {
    os << e.id << " - " << e.nombre;

    os << " [";
    bool primera = true;
    for (const std::string& codigo : e.asignaturas) {
        if (!primera) os << ", ";
        os << codigo;
        primera = false;
    }
    os << "]";

    return os;
}