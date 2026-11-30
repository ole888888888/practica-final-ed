#include "include/Asignatura.h"
#include "include/Estudiante.h"

#include <iostream>

//Constructor que inicializa a cero
  Asignatura(){
    codigo = "";
    nombre = "";
    //NOTA: set ya inicializa a vacio cuando se declara el dato
  }

  //Constructor con dos parametros
  Asignatura(const std::string& codigo, const std::string& nombre){
    this->codigo = codigo;
    this->nombre = nombre;
  }

  //Devuelve si una asignatura es menor a otra (por codigo)
  bool operator<(const Asignatura& otro) const{
    return this->codigo < otro.codigo;
  }
