/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN X
//
/*
En esta versión se realiza la misma tarea que en la versión simple pero con un 
número indeterminado de puntos. Los puntos que marcan los vértices de la ruta 
se leerán y se guardarán en un array de datos Punto2D. La lectura finalizará 
introduciendo FIN cuando se solicite la coordenada x de un punto.
*/
/***************************************************************************/

#include <iostream>
#include <string>
#include <cmath>
using namespace std;

// Tipo de dato Punto2D

struct Punto2D {
    int x;
    int y;
};

int main() {

    // Declaracion de variables y constantes

    const int MAX_PUNTOS = 100;
    Punto2D puntos[MAX_PUNTOS];

    int num_puntos = 0;

    string entrada;

    double pendiente;
    double ordenada_origen;

    // Entrada de datos

    cout << "Introduce la coordenada X del punto inicial: ";
    cin >> entrada;

    while (entrada != "FIN" && num_puntos < MAX_PUNTOS) {

        puntos[num_puntos].x = stoi(entrada);

        cout << "Introduce la coordenada Y: ";
        cin >> puntos[num_puntos].y;

        num_puntos++;

        if (num_puntos < MAX_PUNTOS) {
            cout << "Introduce la coordenada X del siguiente punto (FIN para terminar): ";
            cin >> entrada;
        }
    }

    // Calculamos y mostramos las rectas

    for (int i = 0; i < num_puntos - 1; i++) {

        // Calculamos la pendiente

        pendiente = (double) (puntos[i + 1].y - puntos[i].y) /
                    (puntos[i + 1].x - puntos[i].x);

        // Calculamos la ordenada en el origen

        ordenada_origen = puntos[i].y - pendiente * puntos[i].x;

        // Mostramos los puntos de la recta

        cout << "Recta " << i + 1 << ":" << endl;

        for (int x = puntos[i].x; x <= puntos[i + 1].x; x++) {

            int y = (int) round(pendiente * x + ordenada_origen);

            cout << "(" << x << ", " << y << ")" << endl;
        }
    }

    return 0;
}
