#pragma once
#include <vector>

// Configuracion general del tablero y puntos
const int TAM = 8;
const int FILAS_CON_FICHAS = 3;
const int PUNTOS_PEON = 1;
const int PUNTOS_DAMA = 3;
const int TAM_CASILLA = 80;
const int ANCHO_PANEL = 300;

// Guarda una coordenada (fila y columna) del tablero
struct Posicion {
    int fila;
    int col;
};

// Guarda una jugada completa: de donde sale, a donde llega y que fichas comio
struct Movimiento {
    Posicion origen;
    Posicion destino;
    std::vector<Posicion> capturadas;

    // Devuelve true si en esta jugada se comio al menos una ficha
    bool esCaptura() const {
        return !capturadas.empty();
    }
};

// Equipos del juego
enum Bando { BLANCAS, NEGRAS };

// CLASE BASE (Padre) - Define lo que toda ficha tiene en comun
class Pieza {
protected:
    Bando bando; // Color de la ficha (BLANCAS o NEGRAS)

public:
    // Constructor: guarda el color cuando nace la ficha
    Pieza(Bando b) {
        bando = b;
    }

    // Destructor virtual para borrar bien las fichas de la memoria
    virtual ~Pieza() {}

    Bando getBando() const {
        return bando;
    }

    // Metodos virtuales puros (Polimorfismo): obligan a Peon y Dama a programarlos
    virtual bool puedeMoverEn(int df) const = 0;
    virtual bool esDama() const = 0;
    virtual int valorEnPuntos() const = 0;
};

// CLASE HIJA 1: Peon (hereda de Pieza)
class Peon : public Pieza {
public:
    Peon(Bando b) : Pieza(b) {}

    // El peon solo avanza hacia adelante: -1 si es blanca (sube), +1 si es negra (baja)
    bool puedeMoverEn(int df) const {
        if (bando == BLANCAS) {
            return df == -1;
        }
        else {
            return df == 1;
        }
    }

    bool esDama() const {
        return false;
    }

    int valorEnPuntos() const {
        return PUNTOS_PEON;
    }
};

// CLASE HIJA 2: Dama (hereda de Pieza)
class Dama : public Pieza {
public:
    Dama(Bando b) : Pieza(b) {}

    // La dama puede moverse tanto hacia arriba (-1) como hacia abajo (+1)
    bool puedeMoverEn(int df) const {
        if (df == -1 || df == 1) {
            return true;
        }
        else {
            return false;
        }
    }

    bool esDama() const {
        return true;
    }

    int valorEnPuntos() const {
        return PUNTOS_DAMA;
    }
};