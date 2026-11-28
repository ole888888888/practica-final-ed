#include "Asignatura.h"
#include "Estudiante.h"
using namespace std;
#include <iostream>
#include <map>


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
