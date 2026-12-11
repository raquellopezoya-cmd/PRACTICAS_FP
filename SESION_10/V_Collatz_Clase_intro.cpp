/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN X
//
/*
Se pide ahora la creación de la clase Collatz que nos permita crear objetos 
sobre los que podamos aplicar las operaciones típicas de este problema:
• Obtener la longitud de la sucesión.
• Consultar/modificar la base.
• Obtener un término de la sucesión.
y resuelva el ejercicio indicado usando la nueva clase.
*/
/***************************************************************************/

#include <iostream>
#include <string>

using namespace std;

// Clase Collatz

class Collatz {
private:
    int base; 

public:
	
    // Constructor
    
    Collatz(int b) {
        base = b;
    }

    // Consultar la base
    
    int GetBase() {
        return base;
    }

    // Modificar la base
    
    void SetBase(int b) {
        base = b;
    }

    // Calcular la longitud de la sucesión
    
    int CalculaLongitud() {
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

    // Obtener un término de la sucesión
    
    int GetTermino(int posicion) {
        int n = base;

        for (int i = 0; i < posicion; i++) {
            if (n % 2 == 0) {
                n = n / 2;
            }
            else {
                n = n * 3 + 1;
            }
        }

        return n;
    }

    // Calcular la sucesión completa
    
    string CalculaSecuencia() {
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
};

// Programa principal

int main() {

    // Declaración de variables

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

    // Cálculos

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

        Collatz sucesion(base);

        secuencia = sucesion.CalculaSecuencia();
        longitud = sucesion.CalculaLongitud();

        cout << "Collatz (" << sucesion.GetBase() << ") = { "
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
