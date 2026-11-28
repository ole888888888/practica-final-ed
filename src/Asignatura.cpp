#include "Asignatura.h"
#include "Estudiante.h"
using namespace std;
#include <iostream>
#include <map>

class Asignatura {
  private:
    string codigo;
    string nombre;
    //Clave id del estudiante
    map<int, Estudiante> estudiantes;

  public:
    //Constructor que inicializa a cero
    Asignatura(){
      codigo = "";
      nombre = "";
      //NOTA: map ya inicializa a vacio cuando se crea el dato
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
