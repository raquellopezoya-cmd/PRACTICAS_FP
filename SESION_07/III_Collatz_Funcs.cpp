/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN VII
//
/*
Suponiendo que la conjetura es cierta, se pide que escriba un programa que lea 
dos valores enteros positivos, uno y otro. Entonces para min = m´in(uno, otro) 
y max = max(uno, otro),
a) Calcule y muestre las secuencias cuyas bases sean min, min+1, . . . ,max,
b) Calcule y muestre su longitud,
Finalmente mostrará la longitud de la secuencia más larga calculada y su base.
*/
/***************************************************************************/

#include <iostream>
#include <string>
using namespace std;

// Funciones Auxiliares

int CalculaLongitud(int base) {
	
    int n = base;
    int longitud = 1;

    while (n != 1) {
        if (n % 2 == 0) {
            n = n / 2;
        }
        else {
            n = n * 3 + 1;
        }

        longitud++;
    }

    return longitud;
}

string CalculaSecuencia(int base) {
	
    int n = base;
    string secuencia = to_string(n);

    while (n != 1) {
        if (n % 2 == 0) {
            n = n / 2;
        }
        else {
            n = n * 3 + 1;
        }

        secuencia = secuencia + ", " + to_string(n);
    }

    return secuencia;
}

// Programa Principal

int main() {
	
    // Declaracion de variables

    int uno, otro;
    int min, max;
    int base;
    int longitud;
    int longitud_maxima;
    int base_maxima;
    string secuencia;

    // Entrada de datos

    do {
        cout << "Introduzca un extremo: ";
        cin >> uno;
    } while (uno <= 0);

    do {
        cout << "Introduzca otro extremo: ";
        cin >> otro;
    } while (otro <= 0);

    // Calculos

    if (uno < otro) {
        min = uno;
        max = otro;
    }
    else {
        min = otro;
        max = uno;
    }

    longitud_maxima = 0;
    base_maxima = min;

    cout << "Calculando las secuencias de Collatz con bases entre "
         << min << " y " << max << endl;

    for (base = min; base <= max; base++) {

        secuencia = CalculaSecuencia(base);
        longitud = CalculaLongitud(base);

        cout << "Collatz (" << base << ") = { "
             << secuencia << " }. Longitud = "
             << longitud << endl;

        if (longitud > longitud_maxima) {
            longitud_maxima = longitud;
            base_maxima = base;
        }
    }

    // Salidas

    cout << "Longitud maxima = " << longitud_maxima
         << ". Base = " << base_maxima << endl;

    return 0;
}
