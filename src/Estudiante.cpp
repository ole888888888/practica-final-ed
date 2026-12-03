#include <iostream>
#include "Estudiante.h"
using namespace std;

// Implementamos el método privado de la clase Estudiante para comparar dos objetos 'Estudiante'
bool Estudiante::operator<(const Estudiante &otro) const
{
    return this.id < otro.id;
}

// Implementamos el constructor por defecto
Estudiante::Estudiante() : id(0), nombre(""), asignaturas() {}

// Implementamos el constructor con dos parámetros
Estudiante::Estudiante(int id, const string &nombre) : id(id), nombre(nombre), asignaturas() {}

// Método de consulta del id
int Estudiante::getId() const
{
    return id;
}

// Método de consulta del nombre
string Estudiante::getNombre() const
{
    return nombre;
}

// Método para serializar la del objeto Estudiante
void Estudiante::mostrar() const
{
    cout << "El estudiante " << id << " con nombre " << nombre << "tiene las siguientes asignaturas: " << endl;
    for (auto it = asignaturas.begin(); it != asignaturas.end(); ++it)
    {
        cout << *it << " ";
    }
}
