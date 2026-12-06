#include <iostream>
#include "include/Tutoria.h"
#include "include/Fecha.h"

Tutoria::Tutoria(const Fecha& fecha, int hora, const std::string& despacho) 
: fecha(fecha), hora(hora), despacho(despacho) {}

const Fecha& Tutoria::getFecha() const { return fecha; }
int Tutoria::getHora() const { return hora; }
const std::string& Tutoria::getDespacho() const { return despacho; }

bool Tutoria::operator<(const Tutoria& otra) const {
	if (fecha < otra.fecha) return true;
	if (otra.fecha < fecha) return false;
	return hora < otra.hora; // Si es el mismo día decidimos por hora.
}

bool Tutoria::operator==(const Tutoria& otra) const {
	return fecha==otra.fecha && hora==otra.hora;
}

std::ostream& operator<<(std::ostream& os, const Tutoria& t) {
	os << t.fecha << " " << t.hora << " - " << t.despacho;
	return os;
}