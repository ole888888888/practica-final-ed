#include "Asignatura.h"
#include "Estudiante.h"
using namespace std;
#include <iostream>
#include <map>

class Asignatura {
  private:
    string codigo;
    string nombre;
    // Set que guarda cuantos estudiantes tiene matriculados una asignatura
    set<Estudiante> estudiantes;

  public:
    //Constructor que inicializa a cero
    Asignatura(){
      codigo = "";
      nombre = "";
      //NOTA: set ya inicializa a vacio cuando se declara el dato
    }

    //Constructor con dos parametros
    Asignatura(const string& codigo, const string& nombre){
      this->codigo = codigo;
      this->nombre = nombre;
    }

    //Devuelve si una asignatura es menor a otra (por codigo)
    bool operator<(const Asignatura& otro) const{
      return this->codigo < otro.codigo;
    }
};
