/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN XIII
//
/*
Ahora le proponemos implementar otra versión de la clase Collatz que
usa un dato SecuenciaEnteros para guardar los términos de la sucesión.
Muy importante: La clase debe mantener su funcionalidad sin cambiar la 
cabecera de los métodos públicos. La mejor prueba es mantener la misma 
función main que en el ejercicio citado al inicio.
*/
/***************************************************************************/

#include <iostream>
#include <string>

using namespace std;

// Clase SecuenciaEnteros

class SecuenciaEnteros {
private:
    static const int TAMANIO = 500;
    int vector_privado[TAMANIO];
    int total_utilizados;

public:
    SecuenciaEnteros() {
        total_utilizados = 0;
    }

    int TotalUtilizados() const {
        return total_utilizados;
    }

    int Capacidad() const {
        return TAMANIO;
    }

    void Aniade(int nuevo) {
        if (total_utilizados < TAMANIO) {
            vector_privado[total_utilizados] = nuevo;
            total_utilizados++;
        }
    }

    int Elemento(int indice) const {
        return vector_privado[indice];
    }
};

// Clase Collatz

class Collatz {
private:
    int base;
    SecuenciaEnteros sec;

    // Calcula todos los terminos de la sucesion y los guarda en sec
    
    void Rellena() {
        sec = SecuenciaEnteros();

        int n = base;
        sec.Aniade(n);

        while (n != 1 && sec.TotalUtilizados() < sec.Capacidad()) {
            if (n % 2 == 0) {
                n = n / 2;
            }
            else {
                n = n * 3 + 1;
            }

            sec.Aniade(n);
        }
    }

public:
    // Constructor sin argumentos

    Collatz (void) {
        base = 1;
        Rellena();
    }

    // Constructor con argumentos

    Collatz (int la_base) {
        if (la_base > 0) {
            base = la_base;
        }
        else {
            base = 1;
        }
        Rellena();
    }

    // Modifica la base y recalcula la secuencia

    void SetBase (int la_base) {
        if (la_base > 0 && la_base != base) {
            base = la_base;
            Rellena();
        }
    }

    // Consulta la base

    int GetBase (void) {
        return base;
    }

    // Obtiene el termino en la posicion indice

    int Valor (int indice) {
        return sec.Elemento(indice);
    }

    // Consulta la longitud de la sucesion

    int Longitud (void) {
        return sec.TotalUtilizados();
    }

    // Devuelve la sucesion como string

    string ToString (void) {
        string cadena = "";
        int n = sec.TotalUtilizados();

        for (int i = 0; i < n; i++) {
            cadena = cadena + to_string(sec.Elemento(i));
            if (i < n - 1) {
                cadena = cadena + ", ";
            }
        }

        return cadena;
    }
};

// Programa principal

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

        Collatz sucesion(base);

        secuencia = sucesion.ToString();
        longitud = sucesion.Longitud();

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
