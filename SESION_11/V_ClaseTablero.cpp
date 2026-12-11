/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN XI
//
/*
Implemente la clase Tablero de acuerdo a las especificaciones de la figura 48. 
Escriba un programa que cree un tablero de 21 filas y 36 columnas, lo enmarque 
con el carácter establecido por defecto y lo muestre. Cree otro tablero con las 
dimensiones por defecto (la máxima capacidad), lo enmarque con el carácter ’@’ 
y lo muestre.
*/
/***************************************************************************/

#include <iostream>
#include <string>
using namespace std;

// Estructura Punto2D

struct Punto2D {
    int x;
    int y;
};

// Clase Tablero

class Tablero {
private:
    static const int NUM_FILAS = 31;
    static const int NUM_COLS = 61;

    char tablero[NUM_FILAS][NUM_COLS];

    int filas_utilizadas;
    int cols_utilizadas;

    static const char PUNTO = 'O';
    static const char TRAZO = 'X';
    static const char HUECO = '.';

    // Transforma la coordenada x en columna

    int ToColumna(Punto2D p) {
        return p.x;
    }

    // Transforma la coordenada y en fila

    int ToFila(Punto2D p) {
        return filas_utilizadas - 1 - p.y;
    }

public:

    // Constructor sin argumentos

    Tablero() {
        filas_utilizadas = NUM_FILAS;
        cols_utilizadas = NUM_COLS;

        RellenaTablero(HUECO);
    }

    // Constructor con dimensiones y caracter inicial

    Tablero(int las_filas, int las_cols, char caracter_inicial) {
        filas_utilizadas = las_filas;
        cols_utilizadas = las_cols;

        RellenaTablero(caracter_inicial);
    }

    // Obtener capacidad maxima de filas

    int CapacidadFilas() {
        return NUM_FILAS;
    }

    // Obtener capacidad maxima de columnas

    int CapacidadColumnas() {
        return NUM_COLS;
    }

    // Obtener filas utilizadas

    int FilasUtilizadas() {
        return filas_utilizadas;
    }

    // Obtener columnas utilizadas

    int ColumnasUtilizadas() {
        return cols_utilizadas;
    }

    // Obtener el caracter del punto

    char ObtenerPunto() {
        return PUNTO;
    }

    // Obtener el caracter del trazo

    char ObtenerTrazo() {
        return TRAZO;
    }

    // Obtener el caracter del hueco

    char ObtenerHueco() {
        return HUECO;
    }

    // Leer una casilla

    char LeeCasilla(int fila, int col) {
        return tablero[fila][col];
    }

    // Modificar una casilla

    void ModificaCasilla(Punto2D p, char nuevo_valor = TRAZO) {
        int fila = ToFila(p);
        int col = ToColumna(p);

        tablero[fila][col] = nuevo_valor;
    }

    // Rellenar todo el tablero utilizado

    void RellenaTablero(char nuevo_valor) {
        for (int i = 0; i < filas_utilizadas; i++) {
            for (int j = 0; j < cols_utilizadas; j++) {
                tablero[i][j] = nuevo_valor;
            }
        }
    }

    // Enmarcar el tablero

    void Marco(char nuevo_valor) {

        // Primera y ultima fila

        for (int j = 0; j < cols_utilizadas; j++) {
            tablero[0][j] = nuevo_valor;
            tablero[filas_utilizadas - 1][j] = nuevo_valor;
        }

        // Primera y ultima columna

        for (int i = 0; i < filas_utilizadas; i++) {
            tablero[i][0] = nuevo_valor;
            tablero[i][cols_utilizadas - 1] = nuevo_valor;
        }
    }

    // Convertir el tablero a string

    string ToString() {
        string resultado = "";

        for (int i = 0; i < filas_utilizadas; i++) {
            for (int j = 0; j < cols_utilizadas; j++) {
                resultado.push_back(tablero[i][j]);
            }

            resultado.push_back('\n');
        }

        return resultado;
    }
};

// Programa principal

int main() {

    // Primer tablero: 21 filas y 36 columnas

    Tablero tablero1(21, 36, '.');

    tablero1.Marco(tablero1.ObtenerPunto());

    cout << "Primer tablero:" << endl;
    cout << tablero1.ToString() << endl;

    // Segundo tablero: dimensiones maximas

    Tablero tablero2;

    tablero2.Marco('@');

    cout << "Segundo tablero:" << endl;
    cout << tablero2.ToString() << endl;

    return 0;
}
