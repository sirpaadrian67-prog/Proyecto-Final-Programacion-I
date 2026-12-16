#include "Interfaz.h"
#include <cstdio>
#include <cstring>

static const COLORREF COLOR_CLARA = RGB(238, 214, 175);
static const COLORREF COLOR_OSCURA = RGB(118, 78, 48);
static const COLORREF COLOR_FICHA_BLANCA = RGB(245, 240, 230);
static const COLORREF COLOR_FICHA_NEGRA = RGB(35, 35, 40);
static const COLORREF COLOR_SELECCION = RGB(255, 215, 0);  // Amarillo
static const COLORREF COLOR_DESTINO = RGB(60, 200, 90);  // Verde
static const COLORREF COLOR_PUEDE_MOVER = RGB(80, 160, 255);  // Azul
static const COLORREF COLOR_CAPTURA = RGB(230, 50, 50);  // Rojo
static const COLORREF COLOR_PANEL = RGB(30, 32, 40);
static const COLORREF COLOR_DORADO = RGB(255, 215, 0);

Interfaz::Interfaz(Juego* j) : juego(j) {}

void Interfaz::procesarClic(int x, int y) {
    int col = x / TAM_CASILLA;
    int fila = y / TAM_CASILLA;
    if (fila >= 0 && fila < TAM && col >= 0 && col < TAM) {
        juego->clicEnCasilla(fila, col);
    }
}

void Interfaz::dibujar(HDC hdcPantalla) const {
    int ancho = TAM * TAM_CASILLA + ANCHO_PANEL;
    int alto = TAM * TAM_CASILLA;

    HDC hdc = CreateCompatibleDC(hdcPantalla);
    HBITMAP bmp = CreateCompatibleBitmap(hdcPantalla, ancho, alto);
    HGDIOBJ oldBmp = SelectObject(hdc, bmp);

    dibujarTablero(hdc);
    dibujarResaltados(hdc);
    dibujarPiezas(hdc);
    dibujarPanel(hdc);

    BitBlt(hdcPantalla, 0, 0, ancho, alto, hdc, 0, 0, SRCCOPY);

    SelectObject(hdc, oldBmp);
    DeleteObject(bmp);
    DeleteDC(hdc);
}

static void dibujarMarco(HDC hdc, int fila, int col, COLORREF color, int grosor) {
    HPEN pen = CreatePen(PS_SOLID, grosor, color);
    HGDIOBJ oldPen = SelectObject(hdc, pen);
    HGDIOBJ oldBrush = SelectObject(hdc, GetStockObject(NULL_BRUSH));
    int m = grosor / 2 + 1;
    Rectangle(hdc, col * TAM_CASILLA + m, fila * TAM_CASILLA + m,
        (col + 1) * TAM_CASILLA - m, (fila + 1) * TAM_CASILLA - m);
    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(pen);
}

void Interfaz::dibujarTablero(HDC hdc) const {
    const Tablero& t = juego->getTablero();
    HBRUSH brClara = CreateSolidBrush(COLOR_CLARA);
    HBRUSH brOscura = CreateSolidBrush(COLOR_OSCURA);

    for (int f = 0; f < TAM; f++) {
        for (int c = 0; c < TAM; c++) {
            RECT r = { c * TAM_CASILLA, f * TAM_CASILLA, (c + 1) * TAM_CASILLA, (f + 1) * TAM_CASILLA };
            FillRect(hdc, &r, t.esCasillaOscura(f, c) ? brOscura : brClara);
        }
    }
    DeleteObject(brClara);
    DeleteObject(brOscura);

    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(70, 70, 70));
    for (int i = 0; i < TAM; i++) {
        char colTxt[2] = { (char)('A' + i), '\0' };
        char filaTxt[4];
        sprintf_s(filaTxt, "%d", TAM - i);
        TextOutA(hdc, i * TAM_CASILLA + 5, TAM * TAM_CASILLA - 18, colTxt, 1);
        TextOutA(hdc, 5, i * TAM_CASILLA + 4, filaTxt, (int)strlen(filaTxt));
    }
}

void Interfaz::dibujarResaltados(HDC hdc) const {
    if (juego->getEstado() == Estado::JUGANDO) {
        for (const Movimiento& m : juego->getMovimientosLegales()) {
            dibujarMarco(hdc, m.origen.fila, m.origen.col, COLOR_PUEDE_MOVER, 3);
        }
    }

    if (!juego->getHaySeleccion()) return;

    Posicion s = juego->getSeleccion();
    HBRUSH brSel = CreateSolidBrush(COLOR_SELECCION);
    RECT rSel = { s.col * TAM_CASILLA, s.fila * TAM_CASILLA,
                  (s.col + 1) * TAM_CASILLA, (s.fila + 1) * TAM_CASILLA };
    FillRect(hdc, &rSel, brSel);
    DeleteObject(brSel);

    HBRUSH brDest = CreateSolidBrush(COLOR_DESTINO);
    HGDIOBJ oldBrush = SelectObject(hdc, brDest);
    int radio = TAM_CASILLA / 5;

    for (const Movimiento& m : juego->getMovimientosSeleccion()) {
        int cx = m.destino.col * TAM_CASILLA + TAM_CASILLA / 2;
        int cy = m.destino.fila * TAM_CASILLA + TAM_CASILLA / 2;
        Ellipse(hdc, cx - radio, cy - radio, cx + radio, cy + radio);

        for (const Posicion& p : m.capturadas) {
            dibujarMarco(hdc, p.fila, p.col, COLOR_CAPTURA, 4);
        }
    }
    SelectObject(hdc, oldBrush);
    DeleteObject(brDest);
}

void Interfaz::dibujarPiezas(HDC hdc) const {
    const Tablero& t = juego->getTablero();
    int radio = (int)(TAM_CASILLA * 0.38f);
    SetBkMode(hdc, TRANSPARENT);

    for (int f = 0; f < TAM; f++) {
        for (int c = 0; c < TAM; c++) {
            Pieza* pieza = t.obtener(f, c);
            if (pieza == nullptr) continue;

            int cx = c * TAM_CASILLA + TAM_CASILLA / 2;
            int cy = f * TAM_CASILLA + TAM_CASILLA / 2;
            bool blanca = (pieza->getBando() == Bando::BLANCAS);

            HBRUSH br = CreateSolidBrush(blanca ? COLOR_FICHA_BLANCA : COLOR_FICHA_NEGRA);
            HPEN pen = CreatePen(PS_SOLID, 2, blanca ? RGB(130, 130, 130) : RGB(15, 15, 18));
            HGDIOBJ oldBr = SelectObject(hdc, br);
            HGDIOBJ oldPen = SelectObject(hdc, pen);

            Ellipse(hdc, cx - radio, cy - radio, cx + radio, cy + radio);

            int rInt = (int)(radio * 0.7f);
            Ellipse(hdc, cx - rInt, cy - rInt, cx + rInt, cy + rInt);

            SelectObject(hdc, oldPen);
            SelectObject(hdc, oldBr);
            DeleteObject(pen);
            DeleteObject(br);

            if (pieza->esDama()) {
                HPEN penDama = CreatePen(PS_SOLID, 3, COLOR_DORADO);
                HGDIOBJ oP = SelectObject(hdc, penDama);
                HGDIOBJ oB = SelectObject(hdc, GetStockObject(NULL_BRUSH));
                int rDama = (int)(radio * 0.55f);
                Ellipse(hdc, cx - rDama, cy - rDama, cx + rDama, cy + rDama);
                SelectObject(hdc, oB);
                SelectObject(hdc, oP);
                DeleteObject(penDama);

                SetTextColor(hdc, COLOR_DORADO);
                TextOutA(hdc, cx - 5, cy - 8, "D", 1);
            }
        }
    }
}

void Interfaz::dibujarPanel(HDC hdc) const {
    int x0 = TAM * TAM_CASILLA;
    int alto = TAM * TAM_CASILLA;
    RECT rPanel = { x0, 0, x0 + ANCHO_PANEL, alto };
    HBRUSH brPanel = CreateSolidBrush(COLOR_PANEL);
    FillRect(hdc, &rPanel, brPanel);
    DeleteObject(brPanel);

    int x = x0 + 20, y = 20;
    const Tablero& t = juego->getTablero();
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(245, 245, 245));

    TextOutA(hdc, x, y, "DAMAS - PROGRAMACION I", 22);
    y += 45;

    char buf[128];
    if (juego->getEstado() == Estado::JUGANDO) {
        SetTextColor(hdc, RGB(200, 200, 200));
        TextOutA(hdc, x, y, "Turno:", 6);

        bool blancas = (juego->getTurno() == Bando::BLANCAS);
        HBRUSH brTurno = CreateSolidBrush(blancas ? COLOR_FICHA_BLANCA : COLOR_FICHA_NEGRA);
        HPEN penTurno = CreatePen(PS_SOLID, 2, RGB(140, 140, 140));
        HGDIOBJ oB = SelectObject(hdc, brTurno);
        HGDIOBJ oP = SelectObject(hdc, penTurno);
        Ellipse(hdc, x + 55, y - 2, x + 75, y + 18);
        SelectObject(hdc, oP);
        SelectObject(hdc, oB);
        DeleteObject(penTurno);
        DeleteObject(brTurno);

        SetTextColor(hdc, RGB(245, 245, 245));
        std::string bandoTxt = Juego::nombreBando(juego->getTurno());
        TextOutA(hdc, x + 85, y, bandoTxt.c_str(), (int)bandoTxt.size());
    }
    else {
        SetTextColor(hdc, COLOR_DORADO);
        TextOutA(hdc, x, y, "FIN DE LA PARTIDA", 17);
    }
    y += 40;

    SetTextColor(hdc, RGB(245, 245, 245));
    sprintf_s(buf, "Blancas: %d fichas | %d pts", t.contarPiezas(Bando::BLANCAS), juego->getPuntos(Bando::BLANCAS));
    TextOutA(hdc, x, y, buf, (int)strlen(buf));
    y += 28;

    sprintf_s(buf, "Negras:  %d fichas | %d pts", t.contarPiezas(Bando::NEGRAS), juego->getPuntos(Bando::NEGRAS));
    TextOutA(hdc, x, y, buf, (int)strlen(buf));
    y += 40;

    SetTextColor(hdc, (juego->getEstado() == Estado::TERMINADO) ? COLOR_DORADO : RGB(102, 191, 255));
    const std::string& msg = juego->getMensaje();
    TextOutA(hdc, x, y, msg.c_str(), (int)msg.size());
    y += 40;

    SetTextColor(hdc, RGB(200, 200, 200));
    TextOutA(hdc, x, y, "Ultimas jugadas:", 16);
    y += 26;

    SetTextColor(hdc, RGB(245, 245, 245));
    const std::vector<std::string>& historial = juego->getHistorial();
    int desde = (int)historial.size() - 8;
    if (desde < 0) desde = 0;
    for (int i = (int)historial.size() - 1; i >= desde; i--) {
        TextOutA(hdc, x + 10, y, historial[i].c_str(), (int)historial[i].size());
        y += 22;
    }

    SetTextColor(hdc, RGB(150, 150, 150));
    TextOutA(hdc, x, alto - 52, "Clic: elegir ficha y destino", 28);
    TextOutA(hdc, x, alto - 30, "R: reiniciar partida", 20);
}