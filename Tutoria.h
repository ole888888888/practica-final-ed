#ifndef TUTORIA_H
#define TUTORIA_H

#include <iostream>
#include <string>
#include "Fecha.h"

class Tutoria {
private:
    Fecha fecha;
    int hora; // 0-23
    std::string despacho;

public:
    Tutoria(const Fecha& fecha, int hora, const std::string& despacho);

    const Fecha& getFecha() const;
    int getHora() const;
    const std::string& getDespacho() const;

    bool operator==(const Tutoria& otra) const;

    friend std::ostream& operator<<(std::ostream& os, const Tutoria& t);
};

#endif