#include <iostream>
#include <ctime>
#include "include/Fecha.h"

bool Fecha::esBisiesto(int anio) {
	return ((anio%4==0 && anio%100!=0)||anio%400==0);
}

int Fecha::diasEnMes(int mes, int anio) {
	switch (mes) {
		case 2: return esBisiesto(anio)? 29: 28;
		case 4: case 6: case 9: case 11: return 30;
		default: return 31;
	}
}

bool Fecha::esValida(int dia, int mes, int anio) {
	return 0 < mes && mes <= 12 && 0 < dia && dia <= diasEnMes(mes,anio);
}

Fecha::Fecha() {
	// Creamos un objeto del tipo time_t y tomamos la hora actual.
	// Mide cuántos segundos han pasado desde el 1 de enero de 1970 a las 00:00:00 UTC. 
	std::time_t t = std::time(nullptr);
	// Transformamos ese tiempo en formato UNIX a un struct tm.
	std::tm* ahora = std::localtime(&t);
	// Asignamos cada uno de los valores.
	dia = ahora->tm_mday;
	mes = ahora->tm_mon+1;
	anio = ahora->tm_year+1900;
}

Fecha::Fecha(int dia, int mes, int anio) : dia(dia),mes(mes),anio(anio) {}

int Fecha::getDia() const { return dia; }
int Fecha::getMes() const { return mes; }
int Fecha::getAnio() const { return anio; }

bool Fecha::operator==(const Fecha& otro) const {
	return dia==otro.dia && mes==otro.mes && anio==otro.anio;
}

bool Fecha::operator!=(const Fecha& otro) const {
	return !(*this==otro);
}

bool Fecha::operator<(const Fecha& otro) const {
	if (anio!=otro.anio) return anio<otro.anio;
	if (mes!=otro.mes) return mes<otro.mes;
	return dia<otro.dia;
}

bool Fecha::operator>(const Fecha& otro) const {
	return otro<*this;
}

bool Fecha::operator<=(const Fecha& otro) const {
	return !(otro<*this);
}

bool Fecha::operator>=(const Fecha& otro) const {
	return !(*this<otro);
}

Fecha Fecha::hoy() {
	return Fecha();
}

std::ostream& operator<<(std::ostream& os, const Fecha& f) {
	os << f.dia << "/" << f.mes << "/" << f.anio;
	return os;
}