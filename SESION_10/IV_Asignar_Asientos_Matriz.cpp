/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN X
//
/*
Escribir un programa para asignar asientos de pasajeros en un avión. El
programa mostrará con una X el asiento que está ya asignado. Después de mostrar 
los asientos disponibles, el programa pregunta por el asiento deseado: el 
usuario teclea un asiento (número de fila, después la letra) y el programa
actualiza la asignación mostrando el esquema anterior. Esto continua hasta que 
todos los asientos se asignen o hasta que el usuario indique que no quiere 
asignar más asientos (introduciendo el valor -1 en el número de la fila).
Si el usuario introduce un asiento ya asignado, el programa mostrará un mensaje
indicando que el asiento está ocupado y volverá a solicitarlo.
*/
/***************************************************************************/

#include <iostream>
using namespace std;

const int NUM_FILAS = 10;
const int NUM_COLUMNAS = 4;

// Funcion para mostrar los asientos

void MostrarAsientos(char asientos[NUM_FILAS][NUM_COLUMNAS]) {

    cout << endl;
    cout << "    A B C D" << endl;

    for (int i = 0; i < NUM_FILAS; i++) {
        cout << i + 1 << "   ";

        for (int j = 0; j < NUM_COLUMNAS; j++) {
            cout << asientos[i][j] << " ";
        }

        cout << endl;
    }

    cout << endl;
}

// Programa principal

int main() {

    // Declaracion de variables

    char asientos[NUM_FILAS][NUM_COLUMNAS];
    int fila;
    int columna;
    char letra;
    int asientos_ocupados = 0;
    bool continuar = true;

    // Inicializamos los asientos

    for (int i = 0; i < NUM_FILAS; i++) {
        for (int j = 0; j < NUM_COLUMNAS; j++) {
            asientos[i][j] = '.';
        }
    }

    // Reservamos asientos

    while (asientos_ocupados < NUM_FILAS * NUM_COLUMNAS &&
           continuar) {

        MostrarAsientos(asientos);

        cout << "Introduzca el numero de fila (-1 para terminar): ";
        cin >> fila;

        if (fila == -1) {
            continuar = false;
        }
        else if (fila < 1 || fila > NUM_FILAS) {
            cout << "Fila no valida." << endl;
        }
        else {

            cout << "Introduzca la letra del asiento (A-D): ";
            cin >> letra;

            columna = -1;

            if (letra == 'A') {
                columna = 0;
            }
            else if (letra == 'B') {
                columna = 1;
            }
            else if (letra == 'C') {
                columna = 2;
            }
            else if (letra == 'D') {
                columna = 3;
            }

            if (columna == -1) {
                cout << "Letra no valida." << endl;
            }
            else if (asientos[fila - 1][columna] == 'X') {
                cout << "El asiento esta ocupado. Elija otro." << endl;
            }
            else {
                asientos[fila - 1][columna] = 'X';
                asientos_ocupados++;
                cout << "Asiento reservado correctamente." << endl;
            }
        }
    }

    // Mostramos el estado final

    MostrarAsientos(asientos);

    if (asientos_ocupados == NUM_FILAS * NUM_COLUMNAS) {
        cout << "Todos los asientos estan ocupados." << endl;
    }
    else {
        cout << "Fin de las reservas." << endl;
    }

    return 0;
}
