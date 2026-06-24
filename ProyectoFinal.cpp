#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <algorithm>
#include <limits>
#include <cstring>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// ------------------------------------------------------------
// Función para configurar la consola UTF-8 (Windows)
// ------------------------------------------------------------
void configurarConsola() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

// ------------------------------------------------------------
// Estructura para guardar puntajes por dificultad
// ------------------------------------------------------------
struct Puntajes {
    int jugador;
    int maquina;
    int empates;
    Puntajes() : jugador(0), maquina(0), empates(0) {}
    void incrementarJugador() { jugador++; }
    void incrementarMaquina() { maquina++; }
    void incrementarEmpate() { empates++; }
    void mostrar() {
        cout << "  Jugador: " << jugador << "  |  Maquina: " << maquina << "  |  Empates: " << empates << endl;
    }
};

// Arreglos globales para puntajes: [0]=Facil, [1]=Normal, [2]=Dificil
Puntajes puntajes3[3];
Puntajes puntajes4[3];

// ------------------------------------------------------------
// Funciones de utilidad (limpieza de pantalla, pausa)
// ------------------------------------------------------------
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void esperarEnter() {
    cout << "\nPresiona Enter para continuar...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// ------------------------------------------------------------
//  3 EN RAYA (TIC-TAC-TOE)
// ------------------------------------------------------------
namespace TresEnRaya {
    const int TAM = 3;
    char tablero[TAM][TAM];

    void inicializar() {
        for (int i = 0; i < TAM; i++)
            for (int j = 0; j < TAM; j++)
                tablero[i][j] = ' ';
    }

    void mostrar() {
        cout << "\n  Tablero 3x3\n";
        cout << "    1   2   3\n";
        for (int i = 0; i < TAM; i++) {
            cout << i + 1 << "  ";
            for (int j = 0; j < TAM; j++) {
                cout << tablero[i][j];
                if (j < TAM - 1) cout << " | ";
            }
            cout << endl;
            if (i < TAM - 1)
                cout << "   -----------\n";
        }
        cout << endl;
    }

    bool hayGanador(char ficha) {
        for (int i = 0; i < TAM; i++) {
            if (tablero[i][0] == ficha && tablero[i][1] == ficha && tablero[i][2] == ficha) return true;
            if (tablero[0][i] == ficha && tablero[1][i] == ficha && tablero[2][i] == ficha) return true;
        }
        if (tablero[0][0] == ficha && tablero[1][1] == ficha && tablero[2][2] == ficha) return true;
        if (tablero[0][2] == ficha && tablero[1][1] == ficha && tablero[2][0] == ficha) return true;
        return false;
    }

    bool tableroLleno() {
        for (int i = 0; i < TAM; i++)
            for (int j = 0; j < TAM; j++)
                if (tablero[i][j] == ' ') return false;
        return true;
    }

    int evaluar() {
        if (hayGanador('O')) return 1;
        if (hayGanador('X')) return -1;
        return 0;
    }

    int minimax(bool esMaximizador) {
        int puntaje = evaluar();
        if (puntaje != 0) return puntaje;
        if (tableroLleno()) return 0;

        if (esMaximizador) {
            int mejor = -10;
            for (int i = 0; i < TAM; i++) {
                for (int j = 0; j < TAM; j++) {
                    if (tablero[i][j] == ' ') {
                        tablero[i][j] = 'O';
                        int val = minimax(false);
                        tablero[i][j] = ' ';
                        mejor = max(mejor, val);
                    }
                }
            }
            return mejor;
        } else {
            int mejor = 10;
            for (int i = 0; i < TAM; i++) {
                for (int j = 0; j < TAM; j++) {
                    if (tablero[i][j] == ' ') {
                        tablero[i][j] = 'X';
                        int val = minimax(true);
                        tablero[i][j] = ' ';
                        mejor = min(mejor, val);
                    }
                }
            }
            return mejor;
        }
    }

    pair<int, int> mejorMovimiento() {
        int mejorVal = -10;
        pair<int, int> mejorMov = {-1, -1};
        for (int i = 0; i < TAM; i++) {
            for (int j = 0; j < TAM; j++) {
                if (tablero[i][j] == ' ') {
                    tablero[i][j] = 'O';
                    int val = minimax(false);
                    tablero[i][j] = ' ';
                    if (val > mejorVal) {
                        mejorVal = val;
                        mejorMov = {i, j};
                    }
                }
            }
        }
        return mejorMov;
    }

    pair<int, int> movimientoAleatorio() {
        vector<pair<int, int>> movs;
        for (int i = 0; i < TAM; i++)
            for (int j = 0; j < TAM; j++)
                if (tablero[i][j] == ' ')
                    movs.push_back({i, j});
        if (movs.empty()) return {-1, -1};
        int idx = rand() % movs.size();
        return movs[idx];
    }

    void jugar(int dificultad) {
        inicializar();
        bool turnoJugador = true;
        bool partidaTerminada = false;
        int resultado = -1;

        while (!partidaTerminada) {
            clearScreen();
            cout << "\n===== 3 EN RAYA =====\n";
            cout << "Tu eres X, la maquina es O\n";
            mostrar();

            if (turnoJugador) {
                int fila, col;
                bool valido = false;
                while (!valido) {
                    cout << "Elige fila (1-3) y columna (1-3): ";
                    cin >> fila >> col;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Entrada invalida. Intenta de nuevo.\n";
                        continue;
                    }
                    fila--; col--;
                    if (fila >= 0 && fila < TAM && col >= 0 && col < TAM && tablero[fila][col] == ' ') {
                        valido = true;
                    } else {
                        cout << "Movimiento invalido. Intenta de nuevo.\n";
                    }
                }
                tablero[fila][col] = 'X';
                if (hayGanador('X')) {
                    resultado = 0;
                    partidaTerminada = true;
                } else if (tableroLleno()) {
                    resultado = 2;
                    partidaTerminada = true;
                }
                turnoJugador = false;
            } else {
                pair<int, int> mov;
                if (dificultad == 0) {
                    mov = movimientoAleatorio();
                } else if (dificultad == 1) {
                    if (rand() % 2 == 0)
                        mov = movimientoAleatorio();
                    else
                        mov = mejorMovimiento();
                } else {
                    mov = mejorMovimiento();
                }
                if (mov.first == -1) {
                    if (!hayGanador('X') && !hayGanador('O') && tableroLleno()) {
                        resultado = 2;
                        partidaTerminada = true;
                    }
                } else {
                    tablero[mov.first][mov.second] = 'O';
                    if (hayGanador('O')) {
                        resultado = 1;
                        partidaTerminada = true;
                    } else if (tableroLleno()) {
                        resultado = 2;
                        partidaTerminada = true;
                    }
                }
                turnoJugador = true;
            }
        }

        clearScreen();
        cout << "\n===== 3 EN RAYA =====\n";
        mostrar();
        cout << "\n--- RESULTADO ---\n";
        if (resultado == 0) {
            cout << "Felicidades! Has ganado.\n";
            puntajes3[dificultad].incrementarJugador();
        } else if (resultado == 1) {
            cout << "La maquina ha ganado. Suerte la proxima!\n";
            puntajes3[dificultad].incrementarMaquina();
        } else {
            cout << "Empate.\n";
            puntajes3[dificultad].incrementarEmpate();
        }

        cout << "\nPuntajes (dificultad actual):\n";
        puntajes3[dificultad].mostrar();
        cout << "\nPuntajes globales 3 en raya:\n";
        cout << "  Facil   -> "; puntajes3[0].mostrar();
        cout << "  Normal  -> "; puntajes3[1].mostrar();
        cout << "  Dificil -> "; puntajes3[2].mostrar();

        esperarEnter();
    }
}

// ------------------------------------------------------------
//  4 EN RAYA (CONECTA 4)
// ------------------------------------------------------------
namespace CuatroEnRaya {
    const int FILAS = 6;
    const int COLUMNAS = 7;
    char tablero[FILAS][COLUMNAS];

    void inicializar() {
        for (int i = 0; i < FILAS; i++)
            for (int j = 0; j < COLUMNAS; j++)
                tablero[i][j] = ' ';
    }

    void mostrar() {
        cout << "\n  Tablero 4 en raya (6x7)\n";
        cout << "  1   2   3   4   5   6   7\n";
        for (int i = 0; i < FILAS; i++) {
            cout << i + 1 << " ";
            for (int j = 0; j < COLUMNAS; j++) {
                cout << "| " << tablero[i][j] << " ";
            }
            cout << "|\n";
            cout << "  ";
            for (int j = 0; j < COLUMNAS; j++) {
                cout << "+---";
            }
            cout << "+\n";
        }
        cout << endl;
    }

    bool columnaValida(int col) {
        return col >= 0 && col < COLUMNAS && tablero[0][col] == ' ';
    }

    int colocarFicha(int col, char ficha) {
        for (int i = FILAS - 1; i >= 0; i--) {
            if (tablero[i][col] == ' ') {
                tablero[i][col] = ficha;
                return i;
            }
        }
        return -1;
    }

    bool hayGanador(char ficha) {
        for (int i = 0; i < FILAS; i++) {
            for (int j = 0; j <= COLUMNAS - 4; j++) {
                if (tablero[i][j] == ficha &&
                    tablero[i][j+1] == ficha &&
                    tablero[i][j+2] == ficha &&
                    tablero[i][j+3] == ficha) return true;
            }
        }
        for (int j = 0; j < COLUMNAS; j++) {
            for (int i = 0; i <= FILAS - 4; i++) {
                if (tablero[i][j] == ficha &&
                    tablero[i+1][j] == ficha &&
                    tablero[i+2][j] == ficha &&
                    tablero[i+3][j] == ficha) return true;
            }
        }
        for (int i = 0; i <= FILAS - 4; i++) {
            for (int j = 0; j <= COLUMNAS - 4; j++) {
                if (tablero[i][j] == ficha &&
                    tablero[i+1][j+1] == ficha &&
                    tablero[i+2][j+2] == ficha &&
                    tablero[i+3][j+3] == ficha) return true;
            }
        }
        for (int i = 3; i < FILAS; i++) {
            for (int j = 0; j <= COLUMNAS - 4; j++) {
                if (tablero[i][j] == ficha &&
                    tablero[i-1][j+1] == ficha &&
                    tablero[i-2][j+2] == ficha &&
                    tablero[i-3][j+3] == ficha) return true;
            }
        }
        return false;
    }

    bool tableroLleno() {
        for (int j = 0; j < COLUMNAS; j++)
            if (tablero[0][j] == ' ') return false;
        return true;
    }

    int evaluarLinea(char linea[4], char ficha) {
        int contFicha = 0, contVacio = 0, contOponente = 0;
        for (int i = 0; i < 4; i++) {
            if (linea[i] == ficha) contFicha++;
            else if (linea[i] == ' ') contVacio++;
            else contOponente++;
        }
        if (contOponente > 0) return 0;
        if (contFicha == 4) return 1000000;
        if (contFicha == 3 && contVacio == 1) return 10000;
        if (contFicha == 2 && contVacio == 2) return 100;
        if (contFicha == 1 && contVacio == 3) return 1;
        return 0;
    }

    int evaluarTablero() {
        int puntaje = 0;
        for (int i = 0; i < FILAS; i++) {
            for (int j = 0; j <= COLUMNAS - 4; j++) {
                char linea[4];
                for (int k = 0; k < 4; k++) linea[k] = tablero[i][j+k];
                puntaje += evaluarLinea(linea, 'O');
            }
        }
        for (int j = 0; j < COLUMNAS; j++) {
            for (int i = 0; i <= FILAS - 4; i++) {
                char linea[4];
                for (int k = 0; k < 4; k++) linea[k] = tablero[i+k][j];
                puntaje += evaluarLinea(linea, 'O');
            }
        }
        for (int i = 0; i <= FILAS - 4; i++) {
            for (int j = 0; j <= COLUMNAS - 4; j++) {
                char linea[4];
                for (int k = 0; k < 4; k++) linea[k] = tablero[i+k][j+k];
                puntaje += evaluarLinea(linea, 'O');
            }
        }
        for (int i = 3; i < FILAS; i++) {
            for (int j = 0; j <= COLUMNAS - 4; j++) {
                char linea[4];
                for (int k = 0; k < 4; k++) linea[k] = tablero[i-k][j+k];
                puntaje += evaluarLinea(linea, 'O');
            }
        }
        return puntaje;
    }

    int minimax(int profundidad, bool esMaximizador, int alpha, int beta) {
        if (hayGanador('O')) return 1000000 + profundidad;
        if (hayGanador('X')) return -1000000 - profundidad;
        if (tableroLleno() || profundidad == 0) return evaluarTablero();

        if (esMaximizador) {
            int mejor = -9999999;
            for (int col = 0; col < COLUMNAS; col++) {
                if (columnaValida(col)) {
                    int fila = colocarFicha(col, 'O');
                    int val = minimax(profundidad - 1, false, alpha, beta);
                    tablero[fila][col] = ' ';
                    mejor = max(mejor, val);
                    alpha = max(alpha, val);
                    if (beta <= alpha) break;
                }
            }
            return mejor;
        } else {
            int mejor = 9999999;
            for (int col = 0; col < COLUMNAS; col++) {
                if (columnaValida(col)) {
                    int fila = colocarFicha(col, 'X');
                    int val = minimax(profundidad - 1, true, alpha, beta);
                    tablero[fila][col] = ' ';
                    mejor = min(mejor, val);
                    beta = min(beta, val);
                    if (beta <= alpha) break;
                }
            }
            return mejor;
        }
    }

    int mejorMovimiento() {
        int mejorVal = -9999999;
        int mejorCol = -1;
        for (int col = 0; col < COLUMNAS; col++) {
            if (columnaValida(col)) {
                int fila = colocarFicha(col, 'O');
                int val = minimax(4, false, -9999999, 9999999);
                tablero[fila][col] = ' ';
                if (val > mejorVal) {
                    mejorVal = val;
                    mejorCol = col;
                }
            }
        }
        return mejorCol;
    }

    int movimientoAleatorio() {
        vector<int> cols;
        for (int j = 0; j < COLUMNAS; j++)
            if (columnaValida(j)) cols.push_back(j);
        if (cols.empty()) return -1;
        return cols[rand() % cols.size()];
    }

    void jugar(int dificultad) {
        inicializar();
        bool turnoJugador = true;
        bool partidaTerminada = false;
        int resultado = -1;

        while (!partidaTerminada) {
            clearScreen();
            cout << "\n===== 4 EN RAYA =====\n";
            cout << "Tu eres X, la maquina es O\n";
            mostrar();

            if (turnoJugador) {
                int col;
                bool valido = false;
                while (!valido) {
                    cout << "Elige columna (1-7): ";
                    cin >> col;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Entrada invalida. Intenta de nuevo.\n";
                        continue;
                    }
                    col--;
                    if (col >= 0 && col < COLUMNAS && columnaValida(col)) {
                        valido = true;
                    } else {
                        cout << "Columna invalida o llena. Intenta de nuevo.\n";
                    }
                }
                colocarFicha(col, 'X');
                if (hayGanador('X')) {
                    resultado = 0;
                    partidaTerminada = true;
                } else if (tableroLleno()) {
                    resultado = 2;
                    partidaTerminada = true;
                }
                turnoJugador = false;
            } else {
                int col;
                if (dificultad == 0) {
                    col = movimientoAleatorio();
                } else if (dificultad == 1) {
                    if (rand() % 2 == 0) col = movimientoAleatorio();
                    else col = mejorMovimiento();
                } else {
                    col = mejorMovimiento();
                }
                if (col == -1) {
                    if (!hayGanador('X') && !hayGanador('O') && tableroLleno()) {
                        resultado = 2;
                        partidaTerminada = true;
                    }
                } else {
                    colocarFicha(col, 'O');
                    if (hayGanador('O')) {
                        resultado = 1;
                        partidaTerminada = true;
                    } else if (tableroLleno()) {
                        resultado = 2;
                        partidaTerminada = true;
                    }
                }
                turnoJugador = true;
            }
        }

        clearScreen();
        cout << "\n===== 4 EN RAYA =====\n";
        mostrar();
        cout << "\n--- RESULTADO ---\n";
        if (resultado == 0) {
            cout << "Felicidades! Has ganado.\n";
            puntajes4[dificultad].incrementarJugador();
        } else if (resultado == 1) {
            cout << "La maquina ha ganado. Suerte la proxima!\n";
            puntajes4[dificultad].incrementarMaquina();
        } else {
            cout << "Empate.\n";
            puntajes4[dificultad].incrementarEmpate();
        }

        cout << "\nPuntajes (dificultad actual):\n";
        puntajes4[dificultad].mostrar();
        cout << "\nPuntajes globales 4 en raya:\n";
        cout << "  Facil   -> "; puntajes4[0].mostrar();
        cout << "  Normal  -> "; puntajes4[1].mostrar();
        cout << "  Dificil -> "; puntajes4[2].mostrar();

        esperarEnter();
    }
}

// ------------------------------------------------------------
//  MENUS
// ------------------------------------------------------------
void mostrarPuntajes() {
    clearScreen();
    cout << "\n========== PUNTAJES GLOBALES ==========\n\n";
    cout << "3 EN RAYA:\n";
    cout << "  Facil   -> "; puntajes3[0].mostrar();
    cout << "  Normal  -> "; puntajes3[1].mostrar();
    cout << "  Dificil -> "; puntajes3[2].mostrar();
    cout << "\n4 EN RAYA:\n";
    cout << "  Facil   -> "; puntajes4[0].mostrar();
    cout << "  Normal  -> "; puntajes4[1].mostrar();
    cout << "  Dificil -> "; puntajes4[2].mostrar();
    esperarEnter();
}

void menuDificultad(const string& juego, void (*funcionJuego)(int)) {
    int opcion;
    do {
        clearScreen();
        cout << "\n========== " << juego << " ==========\n";
        cout << "  Elige dificultad:\n";
        cout << "  1. Facil   (aleatorio)\n";
        cout << "  2. Normal  (50% aleatorio / 50% inteligente)\n";
        cout << "  3. Dificil (100% inteligente)\n";
        cout << "  4. Volver al menu principal\n";
        cout << "  Opcion: ";
        cin >> opcion;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            opcion = 0;
        }
        if (opcion >= 1 && opcion <= 3) {
            funcionJuego(opcion - 1);
        } else if (opcion == 4) {
            return;
        } else {
            cout << "Opcion invalida.\n";
            esperarEnter();
        }
    } while (opcion != 4);
}

void menuPrincipal() {
    int opcion;
    do {
        clearScreen();
        cout << "\n+----------------------------------+\n";
        cout << "|        BIENVENIDO A JUEGOS       |\n";
        cout << "+----------------------------------+\n";
        cout << "|  1. Jugar 3 en raya              |\n";
        cout << "|  2. Jugar 4 en raya              |\n";
        cout << "|  3. Ver puntajes                 |\n";
        cout << "|  4. Salir                        |\n";
        cout << "+----------------------------------+\n";
        cout << "  Opcion: ";
        cin >> opcion;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            opcion = 0;
        }
        switch (opcion) {
            case 1:
                menuDificultad("3 EN RAYA", TresEnRaya::jugar);
                break;
            case 2:
                menuDificultad("4 EN RAYA", CuatroEnRaya::jugar);
                break;
            case 3:
                mostrarPuntajes();
                break;
            case 4:
                cout << "\nGracias por jugar! Hasta luego.\n";
                break;
            default:
                cout << "Opcion invalida.\n";
                esperarEnter();
        }
    } while (opcion != 4);
}

// ------------------------------------------------------------
//  MAIN
// ------------------------------------------------------------
int main() {
    configurarConsola(); // Para que la consola use UTF-8 en Windows
    srand(static_cast<unsigned>(time(nullptr)));
    menuPrincipal();
    return 0;
}