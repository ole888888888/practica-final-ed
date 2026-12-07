/**
 * @file Fecha.h
 * @brief Cabecera de la clase Fecha
 */

#ifndef FECHA
#define FECHA

#include <iostream>

/**
 * @class Fecha
 * @brief Clase que guarda y compara fechas.
 */
class Fecha {
	private:
		int dia;  ///< Dia del mes.
		int mes;  ///< Mes del año.
		int anio; ///< Año.

	public:
		/**
		 * @brief Constructor por defecto.
		 * Inicializa el objeto a la fecha actual.
		 * Hace uso de la biblioteca ctime para ello.
		 */
		Fecha();

		/**
		 * @brief Constructor con parámetros.
		 */
		Fecha(int dia, int mes, int anio);

		/**
		 * @brief Consulta el día.
		 * @note Complejidad: O(1).
		 */
		int getDia() const;

		/**
		 * @brief Consulta el mes.
		 * @note Complejidad: O(1).
		 */
		int getMes() const;

		/**
		 * @brief Consulta el año.
		 * @note Complejidad: O(1).
		 */
		int getAnio() const;

		/**
		 * @brief Operador de igualdad.
		 * La comparación se hace por el día, el mes y el año.
		 * @param otra Fecha con la que comparamos el objeto implícito.
		 * @return true si son iguales, false en caso contrario.
		 * @note Complejidad: O(1).
		 */
		bool operator==(const Fecha& otra) const;

		/**
		 * @brief Operador de desigualdad.
		 * La comparación se hace por el día, el mes y el año.
		 * @param otra Fecha con la que comparamos el objeto implícito.
		 * @return true si son diferentes, false en caso contrario.
		 * @note Complejidad: O(1).
		 */
		bool operator!=(const Fecha& otra) const;

		/**
		 * @brief Operador relacional 'menor que'.
		 * La comparación se hace primero por año luego por mes y por último por día.
		 * @param otra Fecha con la que comparamos el objeto implícito.
		 * @return true si el objeto implícito es menor que el pasado como parámetro, false en caso contrario.
		 * @note Complejidad: O(1).
		 */
		bool operator<(const Fecha& otra) const;

		/**
		 * @brief Operador relacional 'mayor que'.
		 * La comparación se hace primero por año luego por mes y por último por día.
		 * @param otra Fecha con la que comparamos el objeto implícito.
		 * @return true si el objeto implícito es mayor que el pasado como parámetro, false en caso contrario.
		 * @note Complejidad: O(1).
		 */
		bool operator>(const Fecha& otra) const;

		/**
		 * @brief Operador relacional 'menor igual que'.
		 * La comparación se hace primero por año luego por mes y por último por día.
		 * @param otra Fecha con la que comparamos el objeto implícito.
		 * @return true si el objeto implícito es menor o igual que el pasado como parámetro, false en caso contrario.
		 * @note Complejidad: O(1).
		 */
		bool operator<=(const Fecha& otra) const;

		/**
		 * @brief Operador relacional 'mayor igual que'.
		 * La comparación se hace primero por año luego por mes y por último por día.
		 * @param otra Fecha con la que comparamos el objeto implícito.
		 * @return true si el objeto implícito es mayor o igual que el pasado como parámetro, false en caso contrario.
		 * @note Complejidad: O(1).
		 */
		bool operator>=(const Fecha& otra) const;

		/**
		 * @brief Método privado para comprobar si un año es bisiesto.
		 * @param anio Año a comprobar.
		 * @return true si es bisiesto, false en caso contrario.
		 * @note Complejidad: O(1).
		 */
		static bool esBisiesto(int anio);

		/**
		 * @brief Método privado para comprobar los dias que tiene un mes.
		 * @param mes Mes a comprobar.
		 * @param anio Año en el que está el mes a comprobar.
		 * @return Número de días que tiene el mes.
		 * @note Complejidad: O(1).
		 */
		static int diasEnMes(int mes, int anio);

		/**
		 * @brief Método privado para comprobar si la fecha indicada es válida.
		 * @param dia Dia a comprobar.
		 * @param mes Mes a comprobar.
		 * @param anio Año a comprobar. 
		 * @return true si es válida, false en caso contrario.
		 * @note Complejidad: O(1).
		 */
		static bool esValida(int dia, int mes, int anio);

		/**
		 * @brief Consulta la fecha actual.
		 * @return objeto Fecha con el dia, el mes y el año actuales.
		 * @note Complejidad: O(1).
		 */
		static Fecha hoy();

		/**
		 * @brief Escribe una fecha en un flujo de salida.
		 * Formato: dia/mes/año
		 * @param os Flujo de salida en el que se escribe.
    	 * @param f Fecha a escribir.
		 * @return Referencia a os, para poder encadenar salidas.
		 * @note Complejidad: O(1).
		 */
		friend std::ostream& operator<<(std::ostream& os, const Fecha& f);
	
};

#endif