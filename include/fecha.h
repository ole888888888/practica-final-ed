#ifndef FECHA
#define FECHA

#include <iostream>

class Fecha {
	private:
		int dia;
		int mes; 
		int anio;

		static bool esBisiesto(int anio);
		static int diasEnMes(int mes, int anio);
		static bool esValida(int dia, int mes, int anio);
	public:
		/**
		 * @brief Constructor por defecto.
		 * Inicializa el objeto a la fecha actual.
		 */
		Fecha();

		/**
		 * @brief Constructor con parámetros.
		 */
		Fecha(int dia, int mes, int anio);

		int getDia() const;
		int getMes() const;
		int getAnio() const;

		bool operator==(const Fecha& otra) const;
		bool operator!=(const Fecha& otra) const;
		bool operator<(const Fecha& otra) const;
		bool operator>(const Fecha& otra) const;
		bool operator<=(const Fecha& otra) const;
		bool operator>=(const Fecha& otra) const;

		static Fecha hoy();

		friend std::ostream& operator<<(std::ostream& os, const Fecha& f);

}

#endif