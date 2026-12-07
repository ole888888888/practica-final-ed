/**
 * @file Estudiante.cpp
 * @brief Definición de la clase Estudiante.
 */

#include <iostream>
#include <unordered_map>
#include "include/Estudiante.h"
#include "include/Fecha.h"

// Implementamos el constructor por defecto
Estudiante::Estudiante() : id(0), nombre(""), asignaturas(), notas() {}

// Implementamos el constructor con dos parámetros
Estudiante::Estudiante(int id, const std::string &nombre) : id(id), nombre(nombre), asignaturas(), notas() {}

// Método de consulta del id
int Estudiante::getId() const
{
    return id;
}

// Método de consulta del nombre
std::string Estudiante::getNombre() const
{
    return nombre;
}

bool Estudiante::estaMatriculado(const std::string &codigo) const
{
    return asignaturas.count(codigo) > 0;
}

void Estudiante::matricular(const std::string &codigo)
{
    asignaturas.insert(codigo);
}

void Estudiante::desmatricular(const std::string &codigo)
{
    asignaturas.erase(codigo); // Si no existe erase no hace nada.
    notas.erase(codigo);
}

void Estudiante::registrarNota(const std::string &codigo, double nota)
{
    if (estaMatriculado(codigo) && nota >= 0.0 && nota <= 10.0)
    {
        notas[codigo] = nota;
    }
}

double Estudiante::getNota(const std::string &codigo) const
{
    double nota = -1.0;
    std::unordered_map<std::string, double>::const_iterator it = notas.find(codigo);
    if (it != notas.end())
        nota = it->second;
    return nota;
}

bool Estudiante::tieneNota(const std::string &codigo) const
{
    return notas.count(codigo) > 0;
}

double Estudiante::notaMedia() const
{
    double suma = 0.0;

    if (!notas.empty())
    {
        for (const auto &nota : notas)
        {
            suma += nota.second;
        }
        return suma / notas.size();
    }
    else
    {
        return 0.0;
    }
}

// Implementamos el método de la clase Estudiante para comparar dos objetos.
bool Estudiante::operator<(const Estudiante &otro) const
{
    return id < otro.id;
}

std::ostream &operator<<(std::ostream &os, const Estudiante &e)
{
    os << e.id << " - " << e.nombre;

    os << " [";
    bool primera = true;
    for (const std::string &codigo : e.asignaturas)
    {
        if (!primera)
            os << ", ";
        os << codigo;
        primera = false;
    }
    os << "]";

    return os;
}