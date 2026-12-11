/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN XI
//
/*
 Escriba la clase ManipuladorString. Esta clase se encargará de modificar un 
 dato string y realizar cálculos complejos sobre él con funciones no ofertadas 
 por la clase string. 
*/
/***************************************************************************/

#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// Clase ManipuladorString

class ManipuladorString {
private:
    string cadena;

public:
	
    // Constructor sin argumentos
    
    ManipuladorString() {
        cadena = "";
    }

    // Constructor
    
    ManipuladorString(string la_cadena) {
        cadena = la_cadena;
    }

    // Modifica la cadena
    
    void SetCadena(string la_cadena) {
        cadena = la_cadena;
    }

    // Devuelve la cadena
    
    string GetCadena() {
        return cadena;
    }

    // Elimina los primeros separadores
    
    void EliminaPrimerosSeparadores() {
        int i = 0;

        while (i < cadena.length() && cadena.at(i) == ' ') {
            i++;
        }

        cadena = cadena.substr(i);
    }

    // Elimina los ultimos separadores
    
    void EliminaUltimosSeparadores() {
        int i = cadena.length() - 1;

        while (i >= 0 && cadena.at(i) == ' ') {
            i--;
        }

        cadena = cadena.substr(0, i + 1);
    }

    // Elimina los primeros y ultimos separadores
    
    void EliminaPrimerosYUltimosSeparadores() {
        EliminaPrimerosSeparadores();
        EliminaUltimosSeparadores();
    }

    // Convierte la cadena a mayusculas
    
    void ConvierteAMayusculas() {
        for (int i = 0; i < cadena.length(); i++) {
            cadena.at(i) = toupper(cadena.at(i));
        }
    }

    // Convierte la cadena a minusculas
    
    void ConvierteAMinusculas() {
        for (int i = 0; i < cadena.length(); i++) {
            cadena.at(i) = tolower(cadena.at(i));
        }
    }
};

// Programa principal

int main() {
	
	// Declaracion de variables
	
    string nombre;
    
    // Entrada de datos

    cout << "Introduzca un nombre: ";
    getline(cin, nombre);
    
    // Calculos y salidas

    ManipuladorString m(nombre);

    m.EliminaPrimerosYUltimosSeparadores();

    string nombre_limpio = m.GetCadena();

    cout << "Nombre original: " << nombre << endl;
    cout << "Nombre limpio: " << nombre_limpio << endl;

    m.ConvierteAMayusculas();

    cout << "Nombre en mayusculas: " << m.GetCadena() << endl;

    m.ConvierteAMinusculas();

    cout << "Nombre en minusculas: " << m.GetCadena() << endl;

    return 0;
}
