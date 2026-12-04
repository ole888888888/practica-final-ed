/**
 * @file Asignatura.h
 * @brief Cabecera de la clase Asignatura
 */

#ifndef ASIGNATURA
#define ASIGNATURA

#include <iostream>

class Asignatura {
  private:
    std::string codigo;
    std::string nombre;

  public:
    Asignatura();
    Asignatura(const std::string& codigo, const std::string& nombre);
    bool operator<(const Asignatura& otro) const;
    friend std::ostream& operator<<(std::ostream& os, const Asignatura& a);
};

#endif
