#pragma once
#include <vector>
#include "Pieza.h"

class Tablero {
private:
    // MATRIZ DE PUNTEROS (8x8): apunta a un Peon, a una Dama, o a nullptr si esta vacia
    Pieza* casillas[TAM][TAM];

    // Revisa si una ficha enemiga ya fue saltada en este mismo turno para no comerla dos veces
    bool yaCapturada(const std::vector<Posicion>& capturadas, int f, int c) const {
        for (int i = 0; i < (int)capturadas.size(); i++) {
            if (capturadas[i].fila == f && capturadas[i].col == c) {
                return true;
            }
        }
        return false;
    }

    // Busca a que casillas vacias se puede mover una ficha sin comer
    std::vector<Movimiento> movimientosSimples(int f, int c) const {
        std::vector<Movimiento> lista;
        Pieza* pieza = casillas[f][c];

        // Prueba diagonales arriba/abajo (df) e izquierda/derecha (dc)
        for (int df = -1; df <= 1; df += 2) {
            if (!pieza->puedeMoverEn(df)) {
                continue;
            }

            for (int dc = -1; dc <= 1; dc += 2) {
                int paso = 1;
                int nf = f + paso * df;
                int nc = c + paso * dc;

                // Mientras este dentro del tablero y la casilla este vacia
                while (dentro(nf, nc) && casillas[nf][nc] == nullptr) {
                    Movimiento mov;
                    mov.origen.fila = f;
                    mov.origen.col = c;
                    mov.destino.fila = nf;
                    mov.destino.col = nc;
                    lista.push_back(mov);

                    // Si es peon, solo avanza 1 casilla y sale del while
                    if (!pieza->esDama()) {
                        break;
                    }
                    // Si es dama, sigue avanzando casillas en esa diagonal
                    paso++;
                    nf = f + paso * df;
                    nc = c + paso * dc;
                }
            }
        }
        return lista;
    }

    // RECURSION: busca saltos sobre fichas enemigas y se llama a si misma para comer en cadena
    void buscarCapturas(const Pieza* pieza,
        Posicion origen,
        Posicion actual,
        std::vector<Posicion>& capturadas,
        std::vector<Movimiento>& resultado) const {
        // Si ya comio al menos una ficha, guarda esta jugada como valida
        if (!capturadas.empty()) {
            Movimiento mov;
            mov.origen = origen;
            mov.destino = actual;
            mov.capturadas = capturadas;
            resultado.push_back(mov);
        }

        // Revisa las 4 diagonales desde la posicion actual
        for (int df = -1; df <= 1; df += 2) {
            if (!pieza->puedeMoverEn(df)) {
                continue;
            }

            for (int dc = -1; dc <= 1; dc += 2) {
                int paso = 1;
                int fEnem = actual.fila + df;
                int cEnem = actual.col + dc;

                // Busca la primera ficha en esa diagonal
                while (dentro(fEnem, cEnem)) {
                    bool esOrigen = (fEnem == origen.fila && cEnem == origen.col);
                    if (casillas[fEnem][cEnem] != nullptr && !esOrigen) {
                        break;
                    }
                    if (!pieza->esDama()) {
                        break;
                    }
                    paso++;
                    fEnem = actual.fila + paso * df;
                    cEnem = actual.col + paso * dc;
                }

                if (!dentro(fEnem, cEnem)) {
                    continue;
                }

                // Verifica que la ficha encontrada sea del equipo rival y no este ya comida
                Pieza* enemigo = casillas[fEnem][cEnem];
                if (enemigo == nullptr || enemigo->getBando() == pieza->getBando()) {
                    continue;
                }
                if (yaCapturada(capturadas, fEnem, cEnem)) {
                    continue;
                }

                // Busca casillas vacias detras del enemigo para caer ahi
                int salto = 1;
                while (dentro(fEnem + salto * df, cEnem + salto * dc)) {
                    int fSalto = fEnem + salto * df;
                    int cSalto = cEnem + salto * dc;
                    bool saltoEsOrigen = (fSalto == origen.fila && cSalto == origen.col);

                    if (casillas[fSalto][cSalto] != nullptr && !saltoEsOrigen) {
                        break;
                    }

                    Posicion posComida;
                    posComida.fila = fEnem;
                    posComida.col = cEnem;

                    Posicion posNueva;
                    posNueva.fila = fSalto;
                    posNueva.col = cSalto;

                    // Agrega la ficha comida, llama otra vez a buscarCapturas (recursividad) y luego retrocede
                    capturadas.push_back(posComida);
                    buscarCapturas(pieza, origen, posNueva, capturadas, resultado);
                    capturadas.pop_back();

                    if (!pieza->esDama()) {
                        break;
                    }
                    salto++;
                }
            }
        }
    }

    // Inicia la busqueda recursiva de capturas para la ficha en (f, c)
    std::vector<Movimiento> capturasDePieza(int f, int c) const {
        std::vector<Movimiento> resultado;
        std::vector<Posicion> capturadas;
        Posicion inicio;
        inicio.fila = f;
        inicio.col = c;
        buscarCapturas(casillas[f][c], inicio, inicio, capturadas, resultado);
        return resultado;
    }

public:
    // Constructor: limpia la matriz con nullptr y coloca las fichas iniciales
    Tablero() {
        for (int f = 0; f < TAM; f++) {
            for (int c = 0; c < TAM; c++) {
                casillas[f][c] = nullptr;
            }
        }
        colocarPiezasIniciales();
    }

    // Destructor: libera toda la memoria al cerrar el tablero
    ~Tablero() {
        vaciar();
    }

    Tablero(const Tablero&) = delete;
    Tablero& operator=(const Tablero&) = delete;

    // Borra todas las fichas de la memoria (delete) y deja las casillas en nullptr
    void vaciar() {
        for (int f = 0; f < TAM; f++) {
            for (int c = 0; c < TAM; c++) {
                delete casillas[f][c];
                casillas[f][c] = nullptr;
            }
        }
    }

    // Crea los peones blancos y negros con "new" en las casillas oscuras
    void colocarPiezasIniciales() {
        vaciar();
        for (int f = 0; f < TAM; f++) {
            for (int c = 0; c < TAM; c++) {
                if (esCasillaOscura(f, c)) {
                    if (f < FILAS_CON_FICHAS) {
                        casillas[f][c] = new Peon(NEGRAS);
                    }
                    else if (f >= TAM - FILAS_CON_FICHAS) {
                        casillas[f][c] = new Peon(BLANCAS);
                    }
                }
            }
        }
    }

    void colocar(int f, int c, Pieza* pieza) {
        delete casillas[f][c];
        casillas[f][c] = pieza;
    }

    // Verifica que fila y columna esten entre 0 y 7
    bool dentro(int f, int c) const {
        return f >= 0 && f < TAM && c >= 0 && c < TAM;
    }

    // Solo se juega en las casillas oscuras (donde fila + columna es impar)
    bool esCasillaOscura(int f, int c) const {
        return (f + c) % 2 == 1;
    }

    // Devuelve el puntero a la ficha en (f, c) o nullptr si esta vacia
    Pieza* obtener(int f, int c) const {
        if (!dentro(f, c)) {
            return nullptr;
        }
        return casillas[f][c];
    }

    // Recorre la matriz y cuenta cuantas fichas le quedan a un equipo
    int contarPiezas(Bando bando) const {
        int total = 0;
        for (int f = 0; f < TAM; f++) {
            for (int c = 0; c < TAM; c++) {
                if (casillas[f][c] != nullptr && casillas[f][c]->getBando() == bando) {
                    total++;
                }
            }
        }
        return total;
    }

    // Junta todas las jugadas posibles (capturas y movimientos) de todo un equipo
    std::vector<Movimiento> movimientosDeBando(Bando bando) const {
        std::vector<Movimiento> todas;
        for (int f = 0; f < TAM; f++) {
            for (int c = 0; c < TAM; c++) {
                if (casillas[f][c] != nullptr && casillas[f][c]->getBando() == bando) {
                    std::vector<Movimiento> caps = capturasDePieza(f, c);
                    for (int i = 0; i < (int)caps.size(); i++) {
                        todas.push_back(caps[i]);
                    }
                    std::vector<Movimiento> sims = movimientosSimples(f, c);
                    for (int i = 0; i < (int)sims.size(); i++) {
                        todas.push_back(sims[i]);
                    }
                }
            }
        }
        return todas;
    }

    // Mueve la ficha en la matriz, borra las comidas con delete y corona si llega al final
    int aplicar(const Movimiento& m, bool& corono) {
        Pieza* pieza = casillas[m.origen.fila][m.origen.col];
        casillas[m.origen.fila][m.origen.col] = nullptr;
        casillas[m.destino.fila][m.destino.col] = pieza;

        // Suma puntos y elimina de memoria las fichas capturadas
        int puntos = 0;
        for (int i = 0; i < (int)m.capturadas.size(); i++) {
            Posicion p = m.capturadas[i];
            puntos += casillas[p.fila][p.col]->valorEnPuntos();
            delete casillas[p.fila][p.col];
            casillas[p.fila][p.col] = nullptr;
        }

        // Si un peon llega al borde opuesto, se borra el Peon y se crea una Dama con new
        corono = false;
        int filaFinal = TAM - 1;
        if (pieza->getBando() == BLANCAS) {
            filaFinal = 0;
        }

        if (!pieza->esDama() && m.destino.fila == filaFinal) {
            Bando b = pieza->getBando();
            delete pieza;
            casillas[m.destino.fila][m.destino.col] = new Dama(b);
            corono = true;
        }

        return puntos;
    }
};