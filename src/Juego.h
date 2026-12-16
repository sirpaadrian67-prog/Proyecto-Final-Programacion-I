#pragma once
#include <string>
#include <vector>
#include "Tablero.h"

enum Estado { JUGANDO, TERMINADO };

class Juego {
private:
    Tablero tablero;
    Bando turno;                  // De quien es el turno actual
    Estado estado;                // Si siguen jugando o ya termino
    Bando ganador;
    int puntos[2];                // [0] = puntos blancas, [1] = puntos negras

    bool haySeleccion;            // True si el jugador hizo clic en una ficha suya
    Posicion seleccion;           // Fila y columna de la ficha seleccionada

    std::vector<Movimiento> movimientosLegales;     // Todas las jugadas validas del turno
    std::vector<Movimiento> movimientosSeleccion;   // Jugadas de la ficha seleccionada
    std::vector<std::string> historial;             // Lista de jugadas hechas
    std::string mensaje;                            // Aviso que sale en pantalla

    // Devuelve 0 para BLANCAS y 1 para NEGRAS
    int indice(Bando b) const {
        if (b == BLANCAS) {
            return 0;
        }
        else {
            return 1;
        }
    }

    // Devuelve el equipo contrario
    Bando rival(Bando b) const {
        if (b == BLANCAS) {
            return NEGRAS;
        }
        else {
            return BLANCAS;
        }
    }

    // Convierte coordenadas (fila, col) a texto tipo "A1" o "C3" para el historial
    std::string nombreCasilla(Posicion p) const {
        std::string nombre = "";
        char letra = 'A' + p.col;
        nombre += letra;
        nombre += std::to_string(TAM - p.fila);
        return nombre;
    }

    // Calcula las jugadas del turno y revisa si alguien ya gano
    void prepararTurno() {
        movimientosLegales = tablero.movimientosDeBando(turno);

        // Si el equipo actual tiene 0 fichas o no puede mover nada, pierde
        if (tablero.contarPiezas(turno) == 0 || movimientosLegales.empty()) {
            estado = TERMINADO;
            ganador = rival(turno);
            mensaje = "Ganan las " + nombreBando(ganador) + "!";
        }
    }

    // Ejecuta la jugada elegida, suma puntos, guarda en el historial y cambia el turno
    void ejecutar(const Movimiento& m) {
        bool corono = false;
        int ganados = tablero.aplicar(m, corono);
        puntos[indice(turno)] += ganados;

        std::string texto = "N: ";
        if (turno == BLANCAS) {
            texto = "B: ";
        }
        texto += nombreCasilla(m.origen) + "-" + nombreCasilla(m.destino);
        if (m.esCaptura()) {
            texto += " x" + std::to_string(m.capturadas.size());
        }
        if (corono) {
            texto += " (Dama)";
        }
        historial.push_back(texto);

        if (corono) {
            mensaje = "Corono una DAMA!";
        }
        else if (m.capturadas.size() > 1) {
            mensaje = "Captura multiple de " + std::to_string(m.capturadas.size()) + "!";
        }
        else if (m.esCaptura()) {
            mensaje = "Ficha capturada";
        }
        else {
            mensaje = "";
        }

        // Limpia seleccion y pasa el turno al rival
        haySeleccion = false;
        movimientosSeleccion.clear();
        turno = rival(turno);
        prepararTurno();
    }

public:
    Juego() {
        reiniciar();
    }

    // Deja el tablero y los marcadores listos para empezar una partida nueva
    void reiniciar() {
        tablero.colocarPiezasIniciales();
        turno = BLANCAS;
        estado = JUGANDO;
        ganador = BLANCAS;
        puntos[0] = 0;
        puntos[1] = 0;
        haySeleccion = false;
        movimientosSeleccion.clear();
        historial.clear();
        mensaje = "Empiezan las BLANCAS";
        prepararTurno();
    }

    // Se ejecuta cada vez que el jugador hace clic en una casilla del tablero
    void clicEnCasilla(int fila, int col) {
        if (estado == TERMINADO) {
            return;
        }

        // Si ya tenia una ficha elegida y hace clic en un destino verde, mueve la ficha
        if (haySeleccion) {
            for (int i = 0; i < (int)movimientosSeleccion.size(); i++) {
                Movimiento m = movimientosSeleccion[i];
                if (m.destino.fila == fila && m.destino.col == col) {
                    ejecutar(m);
                    return;
                }
            }
        }

        // Si hace clic en una ficha de su propio equipo, la selecciona
        Pieza* pieza = tablero.obtener(fila, col);
        if (pieza != nullptr && pieza->getBando() == turno) {
            movimientosSeleccion.clear();
            for (int i = 0; i < (int)movimientosLegales.size(); i++) {
                if (movimientosLegales[i].origen.fila == fila && movimientosLegales[i].origen.col == col) {
                    movimientosSeleccion.push_back(movimientosLegales[i]);
                }
            }

            if (movimientosSeleccion.empty()) {
                haySeleccion = false;
                mensaje = "Esa ficha no puede moverse";
            }
            else {
                haySeleccion = true;
                seleccion.fila = fila;
                seleccion.col = col;
                mensaje = "Elige a donde mover";
            }
            return;
        }

        // Si hace clic en cualquier otro lado, deselecciona
        haySeleccion = false;
        movimientosSeleccion.clear();
    }

    // Funciones de lectura (Getters) para que Interfaz dibuje el estado actual
    const Tablero& getTablero() const { return tablero; }
    Bando getTurno() const { return turno; }
    Estado getEstado() const { return estado; }
    Bando getGanador() const { return ganador; }
    int getPuntos(Bando b) const { return puntos[indice(b)]; }
    bool getHaySeleccion() const { return haySeleccion; }
    Posicion getSeleccion() const { return seleccion; }
    const std::vector<Movimiento>& getMovimientosLegales() const { return movimientosLegales; }
    const std::vector<Movimiento>& getMovimientosSeleccion() const { return movimientosSeleccion; }
    const std::vector<std::string>& getHistorial() const { return historial; }
    const std::string& getMensaje() const { return mensaje; }

    static std::string nombreBando(Bando b) {
        if (b == BLANCAS) {
            return "BLANCAS";
        }
        else {
            return "NEGRAS";
        }
    }
};