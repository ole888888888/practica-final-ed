/**
 * @file Tutoria.h
 * @brief Cabecera de la clase Tutoria
 */

#ifndef TUTORIA_H
#define TUTORIA_H

#include <iostream>
#include <string>
#include "Fecha.h"

/**
 * @brief Clase que guarda las tutorias.
 */
class Tutoria {
private:
    Fecha fecha;
    int hora; // 0-23
    std::string despacho;

public:

    /**
	 * @brief Constructor con 3 parametros.
	 */
    Tutoria(const Fecha& fecha, int hora, const std::string& despacho);

    /**
	 * @brief Consulta la fecha de la tutoria.
	 */
    const Fecha& getFecha() const;
    
    /**
	 * @brief Consulta la hora de la tutoria.
	 */
    int getHora() const;

    /**
	 * @brief Consulta el despacho de la tutoria.
	 */
    const std::string& getDespacho() const;

    /**
     * @brief Operador menor que.
     * Es necesario para poder usar esta clase como parte de un set.
     * La comparación se hace por fecha y la hora.
     * @param otra Tutoria con la que comparamos el objeto implícito.
     * @return true si this tiene una fecha anterior que otra, false en caso contrario.
     */
    bool operator<(const Tutoria& otra) const;

    /**
	 * @brief Operador de igualdad.
	 * La comparación se hace por la fecha y la hora.
	 * @param otra Tutoria con la que comparamos el objeto implícito.
	 * @return true si son iguales, false en caso contrario.
	 */
    bool operator==(const Tutoria& otra) const;

    /**
	 * @brief Escribe una tutoria en un flujo de salida.
	 * Formato: fecha hora - despacho
	 * @param os Flujo de salida en el que se escribe.
     * @param f Tutoria a escribir.
	 * @return Referencia a os, para poder encadenar salidas.
	 */
    friend std::ostream& operator<<(std::ostream& os, const Tutoria& t);
};

#endif