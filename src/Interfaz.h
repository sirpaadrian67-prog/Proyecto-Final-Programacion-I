#pragma once
#include <windows.h>
#include "Juego.h"

class Interfaz {
private:
    Juego* juego;

    void dibujarTablero(HDC hdc) const;
    void dibujarResaltados(HDC hdc) const;
    void dibujarPiezas(HDC hdc) const;
    void dibujarPanel(HDC hdc) const;

public:
    Interfaz(Juego* j);
    void procesarClic(int x, int y);
    void dibujar(HDC hdc) const;
};