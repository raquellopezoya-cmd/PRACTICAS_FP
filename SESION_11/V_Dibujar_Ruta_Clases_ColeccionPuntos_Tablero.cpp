/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN XI
//
/*
En este ejercicio debe reescribir la solución al ejercicio 68 de la Relación de 
Problemas IV usando las clases:
• ColeccionPuntos: Un objeto de esta clase sustituye a un array de datos 
Punto2D. Su estructura se detalla en la figura 49. Siga usando el struct 
Punto2D para representar un punto en un espacio 2D.
• Tablero: Sustituye a la matriz bidimensional de datos char donde se “dibuja”.
Use la clase Tablero con la estructura básica detallada en la figura 48 y añada
las funciones que precise.
*/
/***************************************************************************/

#include <iostream>
#include <string>
#include <cmath>
using namespace std;

// Estructura Punto2D

struct Punto2D {
    int x;
    int y;
};

// Funciones para gestionar puntos

Punto2D SetPunto2D(double x, double y) {
    Punto2D p;
    p.x = round(x);
    p.y = round(y);
    return p;
}

double GetAbscisa(Punto2D p) {
    return p.x;
}

double GetOrdenada(Punto2D p) {
    return p.y;
}

string ToStringPunto(Punto2D p) {
    return "(" + to_string(p.x) + ", " + to_string(p.y) + ")";
}

// Clase ColeccionPuntos

class ColeccionPuntos {
private:
    static const int CAPACIDAD = 100;

    Punto2D vector_privado[CAPACIDAD];
    int total_utilizados;

public:

    // Constructor

    ColeccionPuntos() {
        total_utilizados = 0;
    }

    // Devuelve la capacidad maxima

    int Capacidad() {
        return CAPACIDAD;
    }

    // Devuelve el numero de puntos utilizados

    int Utilizados() {
        return total_utilizados;
    }

    // Anade un punto

    void Aniade(Punto2D nuevo_punto) {
        if (total_utilizados < CAPACIDAD) {
            vector_privado[total_utilizados] = nuevo_punto;
            total_utilizados++;
        }
    }

    // Modifica un punto

    void Modifica(int posicion, Punto2D nuevo_punto) {
        if (posicion >= 0 && posicion < total_utilizados) {
            vector_privado[posicion] = nuevo_punto;
        }
    }

    // Devuelve un punto

    Punto2D Elemento(int posicion) {
        return vector_privado[posicion];
    }

    // Convierte la coleccion a string

    string ToString(string titulo = "") {
        string resultado = titulo;

        for (int i = 0; i < total_utilizados; i++) {
            resultado = resultado + "\n";
            resultado = resultado + to_string(i) + ": ";
            resultado = resultado + ToStringPunto(vector_privado[i]);
        }

        return resultado;
    }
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

    // Transforma coordenada x en columna

    int ToColumna(Punto2D p) {
        return p.x;
    }

    // Transforma coordenada y en fila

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

    // Constructor con argumentos

    Tablero(int las_filas, int las_cols, char caracter_inicial) {
        filas_utilizadas = las_filas;
        cols_utilizadas = las_cols;

        RellenaTablero(caracter_inicial);
    }

    // Consultar capacidades

    int CapacidadFilas() {
        return NUM_FILAS;
    }

    int CapacidadColumnas() {
        return NUM_COLS;
    }

    int FilasUtilizadas() {
        return filas_utilizadas;
    }

    int ColumnasUtilizadas() {
        return cols_utilizadas;
    }

    // Obtener caracteres

    char ObtenerPunto() {
        return PUNTO;
    }

    char ObtenerTrazo() {
        return TRAZO;
    }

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

        if (fila >= 0 && fila < filas_utilizadas &&
            col >= 0 && col < cols_utilizadas) {

            tablero[fila][col] = nuevo_valor;
        }
    }

    // Rellenar el tablero

    void RellenaTablero(char nuevo_valor) {
        for (int i = 0; i < filas_utilizadas; i++) {
            for (int j = 0; j < cols_utilizadas; j++) {
                tablero[i][j] = nuevo_valor;
            }
        }
    }

    // Enmarcar el tablero

    void Marco(char nuevo_valor) {

        for (int j = 0; j < cols_utilizadas; j++) {
            tablero[0][j] = nuevo_valor;
            tablero[filas_utilizadas - 1][j] = nuevo_valor;
        }

        for (int i = 0; i < filas_utilizadas; i++) {
            tablero[i][0] = nuevo_valor;
            tablero[i][cols_utilizadas - 1] = nuevo_valor;
        }
    }

    // Dibujar una recta entre dos puntos

    void DibujaRecta(Punto2D origen, Punto2D final, char valor) {

        int dx = final.x - origen.x;
        int dy = final.y - origen.y;

        int pasos = abs(dx);

        if (abs(dy) > pasos) {
            pasos = abs(dy);
        }

        if (pasos == 0) {
            ModificaCasilla(origen, valor);
        }
        else {
            double incremento_x = (double) dx / pasos;
            double incremento_y = (double) dy / pasos;

            for (int i = 0; i <= pasos; i++) {

                int x = round(origen.x + i * incremento_x);
                int y = round(origen.y + i * incremento_y);

                Punto2D p = SetPunto2D(x, y);

                ModificaCasilla(p, valor);
            }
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

    // Declaracion de variables

    ColeccionPuntos ruta;
    Tablero mapa;

    string entrada_x;
    int x, y;

    double longitud_total = 0;

    // Lectura de los puntos

    cout << "Introduzca las coordenadas de la ruta." << endl;
    cout << "Escriba FIN para terminar." << endl;

    do {
        cout << "Coordenada x: ";
        cin >> entrada_x;

        if (entrada_x != "FIN") {

            x = stoi(entrada_x);

            cout << "Coordenada y: ";
            cin >> y;

            if (x >= 0 && x < mapa.ColumnasUtilizadas() &&
                y >= 0 && y < mapa.FilasUtilizadas()) {

                Punto2D p = SetPunto2D(x, y);
                ruta.Aniade(p);
            }
            else {
                cout << "Coordenadas fuera del tablero." << endl;
            }
        }

    } while (entrada_x != "FIN" && ruta.Utilizados() < ruta.Capacidad());

    // Mostrar los puntos de la ruta

    cout << endl;
    cout << ruta.ToString("Puntos de la ruta:") << endl;

    // Dibujar las rectas y calcular la longitud

    for (int i = 0; i < ruta.Utilizados() - 1; i++) {

        Punto2D origen = ruta.Elemento(i);
        Punto2D final = ruta.Elemento(i + 1);

        mapa.DibujaRecta(origen, final, mapa.ObtenerTrazo());

        int dx = final.x - origen.x;
        int dy = final.y - origen.y;

        longitud_total = longitud_total +
                         sqrt(dx * dx + dy * dy);
    }

    // Dibujar los puntos de la ruta

    for (int i = 0; i < ruta.Utilizados(); i++) {
        mapa.ModificaCasilla(ruta.Elemento(i), mapa.ObtenerPunto());
    }

    // Mostrar el tablero

    cout << endl;
    cout << "Representacion de la ruta:" << endl;
    cout << mapa.ToString();

    // Mostrar longitud total

    cout << endl;
    cout << "Longitud total de la ruta: "
         << longitud_total << endl;

    return 0;
}
