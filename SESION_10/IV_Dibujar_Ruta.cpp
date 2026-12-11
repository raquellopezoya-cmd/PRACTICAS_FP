/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN X
//
/*
Ahora se representará sobre un tablero las líneas que delimitan los pares de 
puntos guardados en el array y se mostrará la longitud total de la ruta.
*/
/***************************************************************************/

#include <iostream>
#include <string>
#include <cmath>

using namespace std;

struct Punto2D {
    int x;
    int y;
};

const int NUM_FILAS = 31;
const int NUM_COLS = 41;
const int MAX_PUNTOS = 100;

const char PUNTO = 'O';
const char TRAZO = 'X';
const char HUECO = '.';

// Funcion para dibujas un segmento

void DibujaSegmento(char tablero[NUM_FILAS][NUM_COLS],
                    Punto2D inicial, Punto2D final) {

    int dx = final.x - inicial.x;
    int dy = final.y - inicial.y;

    int signo_x = 1;
    int signo_y = 1;

    if (dx < 0) {
        signo_x = -1;
        dx = -dx;
    }

    if (dy < 0) {
        signo_y = -1;
        dy = -dy;
    }

    int diferencia = dx - dy;

    int x = inicial.x;
    int y = inicial.y;

    bool terminado = false;

    while (!terminado) {

        int fila = NUM_FILAS - 1 - y;
        int columna = x;

        if (x >= 0 && x < NUM_COLS &&
            y >= 0 && y < NUM_FILAS) {

            if (x == inicial.x && y == inicial.y) {
                tablero[fila][columna] = PUNTO;
            }
            else if (x == final.x && y == final.y) {
                tablero[fila][columna] = PUNTO;
            }
            else if (tablero[fila][columna] != PUNTO) {
                tablero[fila][columna] = TRAZO;
            }
        }

        if (x == final.x && y == final.y) {
            terminado = true;
        }
        else {
            int doble_diferencia = 2 * diferencia;

            if (doble_diferencia > -dy) {
                diferencia = diferencia - dy;
                x = x + signo_x;
            }

            if (doble_diferencia < dx) {
                diferencia = diferencia + dx;
                y = y + signo_y;
            }
        }
    }
}

int main() {
	
	// Declaracion de variables

    Punto2D puntos[MAX_PUNTOS];
    int num_puntos = 0;

    string entrada;
    bool fin = false;

    char tablero[NUM_FILAS][NUM_COLS];

    double longitud_total = 0;

    // Inicializar el tablero
    
    for (int i = 0; i < NUM_FILAS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            tablero[i][j] = HUECO;
        }
    }

    // Leer los puntos
    
    while (!fin && num_puntos < MAX_PUNTOS) {

        cout << "Introduce la coordenada X (FIN para terminar): ";
        cin >> entrada;

        if (entrada == "FIN") {
            fin = true;
        }
        else {
            puntos[num_puntos].x = stoi(entrada);

            cout << "Introduce la coordenada Y: ";
            cin >> puntos[num_puntos].y;

            num_puntos++;
        }
    }

    // Marcar los vértices
    
    for (int i = 0; i < num_puntos; i++) {
        int fila = NUM_FILAS - 1 - puntos[i].y;
        int columna = puntos[i].x;

        if (fila >= 0 && fila < NUM_FILAS &&
            columna >= 0 && columna < NUM_COLS) {
            tablero[fila][columna] = PUNTO;
        }
    }
    
    // Salidas

    // Dibujar los segmentos y calcular la longitud
    
    for (int i = 0; i < num_puntos - 1; i++) {

        double dx = puntos[i + 1].x - puntos[i].x;
        double dy = puntos[i + 1].y - puntos[i].y;

        longitud_total += sqrt(pow(dx, 2) + pow(dy, 2));

        DibujaSegmento(tablero, puntos[i], puntos[i + 1]);
    }

    // Mostrar el tablero
    
    cout << endl;

    for (int i = 0; i < NUM_FILAS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            cout << tablero[i][j] << " ";
        }
        cout << endl;
    }

    // Mostrar la longitud total
    
    cout << endl;
    cout << "Longitud total del recorrido: " << longitud_total << endl;

    return 0;
}
