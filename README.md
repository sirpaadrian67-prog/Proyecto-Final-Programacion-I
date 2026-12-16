# Damas — Proyecto Final Programación I

Juego de damas para dos jugadores en la misma computadora, hecho en **C++** con interfaz gráfica usando **raylib**.

## Cómo ejecutarlo

1. Abrir `Damas.sln` con Visual Studio (doble clic).
2. Arriba elegir **Debug** o **Release** y **x64**.
3. Presionar **F5** (o el botón ▶).

raylib ya viene incluido en la carpeta `raylib/`, así que no hay que instalar nada más.

## Cómo se juega

- Clic en una ficha propia para elegirla y luego clic en la casilla verde a donde se quiere mover.
- Las fichas con **borde azul** son las que se pueden mover en ese turno.
- Las fichas con **marco rojo** son las que se comerían con esa jugada.
- **R** reinicia la partida.

### Reglas implementadas

| Regla | Dónde está |
|---|---|
| El peón avanza una casilla en diagonal, solo hacia adelante | `Peon::puedeMoverEn` en `Pieza.cpp` |
| La dama se mueve hacia adelante y hacia atrás | `Dama::puedeMoverEn` en `Pieza.cpp` |
| Se come saltando una ficha enemiga | `Tablero::buscarCapturas` en `Tablero.cpp` |
| Captura múltiple: si se puede seguir comiendo, se sigue | `Tablero::buscarCapturas` (recursiva) |
| La captura es obligatoria | `Tablero::movimientosDeBando` |
| Un peón que llega a la última fila se corona dama | `Tablero::aplicar` |
| Pierde quien se queda sin fichas o sin jugadas | `Juego::prepararTurno` |
| Puntos: 1 por peón y 3 por dama capturados | `Config.h` y `valorEnPuntos()` |

## Estructura del código

```
src/
  Config.h        Constantes (tamaño del tablero, puntos, tamaño de ventana)
  Pieza.h/.cpp    Clases Pieza (base), Peon y Dama  -> herencia y polimorfismo
  Movimiento.h    Structs Posicion y Movimiento
  Tablero.h/.cpp  Matriz de punteros + algoritmo RECURSIVO de capturas
  Juego.h/.cpp    Turnos, selección, puntos, historial, victoria
  Interfaz.h/.cpp Todo lo gráfico con raylib (dibujar y leer el mouse)
  main.cpp        Crea la ventana y ejecuta el ciclo del juego
```

La **lógica** (Pieza, Tablero, Juego) no sabe nada de gráficos. La **Interfaz** solo lee el estado del juego y lo dibuja.

## Dónde se cumple cada requisito

### Programación orientada a objetos
- **Clases y objetos:** `Pieza`, `Peon`, `Dama`, `Tablero`, `Juego` e `Interfaz`.
- **Encapsulamiento:** los atributos son `private` o `protected` y se accede a ellos con métodos (`getTurno()`, `obtener()`, etc.).
- **Herencia:** `Peon` y `Dama` heredan de `Pieza`.
- **Polimorfismo:** `Pieza` tiene métodos `virtual ... = 0`. El tablero llama a `pieza->puedeMoverEn(df)` sin saber si es Peon o Dama, y cada clase responde a su manera.

### Punteros y memoria dinámica
- El tablero es una **matriz de punteros**: `Pieza* casillas[TAM][TAM]`. Si una casilla está vacía, vale `nullptr`.
- Las piezas se crean con `new Peon(...)` y se destruyen con `delete` cuando son capturadas (`Tablero::aplicar`).
- **Coronación:** se hace `delete` del Peon y `new Dama(...)` en la misma casilla.
- El destructor `~Tablero()` libera todas las piezas. `Pieza` tiene **destructor virtual** para que `delete` funcione bien con punteros a la clase base.
- `main` crea el juego con `new Juego()`, y la `Interfaz` guarda un puntero `Juego*`.

### Matrices y vectores
- **Matriz:** el tablero de 8x8, recorrido con dos `for` en `contarPiezas`, `movimientosDeBando` y `colocarPiezasIniciales`.
- **Vectores:**
  - `std::vector<Movimiento>`: jugadas legales.
  - `std::vector<Posicion>`: fichas capturadas en una cadena.
  - `std::vector<std::string>`: historial de jugadas.

### Recursión (`Tablero::buscarCapturas`)
1. Desde la casilla actual se prueban las 4 diagonales.
2. Si hay una ficha enemiga al lado y la casilla de atrás está vacía, se **salta** y se **llama otra vez a la misma función** desde la nueva casilla.
3. **Caso base:** desde la casilla actual ya no se puede comer nada. Si en el camino se comió algo, esa cadena se guarda como jugada.
4. **Backtracking:** antes de la llamada se hace `push_back` de la ficha comida y después `pop_back`, para poder probar otros caminos.
5. No se puede comer dos veces la misma ficha (`yaCapturada`).

### Iteración
Recorridos de la matriz con `for` anidados, recorridos de vectores con `for (const Movimiento& m : ...)` y el ciclo principal `while (!WindowShouldClose())`.

## Guía de modificaciones en vivo

| Si el docente pide… | Qué cambiar |
|---|---|
| Tablero de 10x10 | `TAM = 10` en `Config.h` |
| Más o menos filas de fichas al inicio | `FILAS_CON_FICHAS` en `Config.h` |
| Cambiar los puntos por captura | `PUNTOS_POR_PEON` / `PUNTOS_POR_DAMA` en `Config.h` |
| Ganar al llegar a X puntos | En `Juego::ejecutar`, justo antes de `// Cambiar de turno`: `if (puntos[indice(turno)] >= X) { haySeleccion = false; estado = Estado::TERMINADO; ganador = turno; mensaje = "Ganan las " + nombreBando(turno) + "!"; return; }` |
| Que empiecen las negras | `turno = Bando::NEGRAS;` en `Juego::reiniciar` |
| Que la captura NO sea obligatoria | En `movimientosDeBando`, devolver `capturas` y `simples` juntos |
| Que el peón pueda comer hacia atrás | En `buscarCapturas`, quitar el `if (!pieza->puedeMoverEn(df)) continue;` |
| Que la dama solo se mueva hacia adelante | `Dama::puedeMoverEn` → `return df == direccionAvance();` |
| Bono por captura múltiple | En `Juego::ejecutar`: `if (m.capturadas.size() > 1) puntos[indice(turno)] += 2;` |
| Que el peón no corone | Comentar el bloque "Coronación" en `Tablero::aplicar` |
| Cambiar colores | Constantes `COLOR_...` al inicio de `Interfaz.cpp` |
| Perder al quedarse con N fichas | En `Juego::prepararTurno`: `tablero.contarPiezas(turno) <= N` |
