/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN X
//
/*
En esta primera fase se trata únicamente de calcular y mostrar las coordenadas 
de los puntos que componen el trazado de la recta entre dos puntos.
No se dibuja nada por lo que no es preciso considerar ningún tablero.
*/
/***************************************************************************/

#include <iostream>
using namespace std;

// Tipo de dato Punto2D

struct Punto2D {
    int x;
    int y;
};

int main() {

    // Declaracion de variables

    Punto2D punto_inicial;
    Punto2D punto_final;

    double pendiente;
    double ordenada_origen;

    // Entrada de datos

    cout << "Introduce la coordenada X del punto inicial: ";
    cin >> punto_inicial.x;

    cout << "Introduce la coordenada Y del punto inicial: ";
    cin >> punto_inicial.y;

    cout << "Introduce la coordenada X del punto final: ";
    cin >> punto_final.x;

    cout << "Introduce la coordenada Y del punto final: ";
    cin >> punto_final.y;

    // Calculamos la pendiente

    pendiente = (double) (punto_final.y - punto_inicial.y) /
                (punto_final.x - punto_inicial.x);

    // Calculamos la ordenada en el origen

    ordenada_origen = punto_inicial.y - pendiente * punto_inicial.x;

    // Mostramos los puntos que forman la recta

    for (int x = punto_inicial.x; x <= punto_final.x; x++) {

        int y = (int) round(pendiente * x + ordenada_origen);

        cout << "(" << x << ", " << y << ")" << endl;
    }

    return 0;
}
