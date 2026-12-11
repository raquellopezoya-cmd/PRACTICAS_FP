/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN XI
//
/*
Reescriba la solución del ejercicio 24 de esta misma Relación de Problemas 
utilizando las clases Lector y ManipuladorString para su resolución.
Finalidad: Trabajar con varias clases en un programa. Dificultad Media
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
	
    ManipuladorString() {
        cadena = "";
    }

    ManipuladorString(string la_cadena) {
        cadena = la_cadena;
    }

    void SetCadena(string la_cadena) {
        cadena = la_cadena;
    }

    string GetCadena() {
        return cadena;
    }

    void EliminaPrimerosSeparadores() {
        int i = 0;

        while (i < cadena.length() && cadena.at(i) == ' ') {
            i++;
        }

        cadena = cadena.substr(i);
    }

    void EliminaUltimosSeparadores() {
        int i = cadena.length() - 1;

        while (i >= 0 && cadena.at(i) == ' ') {
            i--;
        }

        cadena = cadena.substr(0, i + 1);
    }

    void EliminaPrimerosYUltimosSeparadores() {
        EliminaPrimerosSeparadores();
        EliminaUltimosSeparadores();
    }

    void ConvierteAMayusculas() {
        for (int i = 0; i < cadena.length(); i++) {
            cadena.at(i) = toupper(cadena.at(i));
        }
    }

    void ConvierteAMinusculas() {
        for (int i = 0; i < cadena.length(); i++) {
            cadena.at(i) = tolower(cadena.at(i));
        }
    }
};

// Clase Lector

class Lector {
private:
    string titulo;

    // Lee el texto y elimina los espacios de los extremos
    
    string LeeTexto() {
        string entrada;

        cout << titulo;
        getline(cin, entrada);

        ManipuladorString manipulador(entrada);
        manipulador.EliminaPrimerosYUltimosSeparadores();

        return manipulador.GetCadena();
    }

    // Comprueba si el texto es un entero
    
    bool EsEntero(string entrada) {
        if (entrada.length() == 0) {
            return false;
        }

        int i = 0;

        if (entrada.at(0) == '+' || entrada.at(0) == '-') {
            i++;
        }

        if (i == entrada.length()) {
            return false;
        }

        for (; i < entrada.length(); i++) {
            if (entrada.at(i) < '0' || entrada.at(i) > '9') {
                return false;
            }
        }

        return true;
    }

    // Comprueba si el texto es un real
    
    bool EsReal(string entrada) {
        if (entrada.length() == 0) {
            return false;
        }

        int i = 0;
        bool hay_digito = false;
        bool hay_punto = false;

        if (entrada.at(0) == '+' || entrada.at(0) == '-') {
            i++;
        }

        for (; i < entrada.length(); i++) {
            if (entrada.at(i) >= '0' && entrada.at(i) <= '9') {
                hay_digito = true;
            }
            else if (entrada.at(i) == '.' && !hay_punto) {
                hay_punto = true;
            }
            else {
                return false;
            }
        }

        return hay_digito;
    }

public:
	
    // Constructor
    
    Lector(string t = "") {
        titulo = t;
    }

    void SetTitulo(string t) {
        titulo = t;
    }

    // Lectura de un entero
    
    int LeeEntero() {
        string entrada;

        do {
            entrada = LeeTexto();

            if (!EsEntero(entrada)) {
                cout << "Valor incorrecto. Introduzca un entero." << endl;
            }

        } while (!EsEntero(entrada));

        return stoi(entrada);
    }

    // Lectura de un entero en un rango
    
    int LeeEnteroEnRango(int menor, int mayor) {
        int valor;

        do {
            valor = LeeEntero();

            if (valor < menor || valor > mayor) {
                cout << "Valor fuera del rango permitido." << endl;
            }

        } while (valor < menor || valor > mayor);

        return valor;
    }

    // Lectura de un entero mayor o igual que una referencia
    
    int LeeEnteroMayorOIgual(int referencia) {
        int valor;

        do {
            valor = LeeEntero();

            if (valor < referencia) {
                cout << "El valor debe ser mayor o igual que "
                     << referencia << "." << endl;
            }

        } while (valor < referencia);

        return valor;
    }

    // Lectura de un real
    
    double LeeReal() {
        string entrada;

        do {
            entrada = LeeTexto();

            if (!EsReal(entrada)) {
                cout << "Valor incorrecto. Introduzca un real." << endl;
            }

        } while (!EsReal(entrada));

        return stod(entrada);
    }

    // Lectura de un real en un rango
    
    double LeeRealEnRango(double menor, double mayor) {
        double valor;

        do {
            valor = LeeReal();

            if (valor < menor || valor > mayor) {
                cout << "Valor fuera del rango permitido." << endl;
            }

        } while (valor < menor || valor > mayor);

        return valor;
    }

    // Lectura de un real mayor o igual que una referencia
    
    double LeeRealMayorOIgual(double referencia) {
        double valor;

        do {
            valor = LeeReal();

            if (valor < referencia) {
                cout << "El valor debe ser mayor o igual que "
                     << referencia << "." << endl;
            }

        } while (valor < referencia);

        return valor;
    }
};

// Programa principal

int main() {
	
    // Lectura de un entero
    
    Lector lector_temp("Temperatura: ");
    int temp = lector_temp.LeeEntero();

    cout << "Temperatura leida = " << temp << endl;

    // Lectura de una hora
    
    Lector lector_hora;

    lector_hora.SetTitulo("Introduzca hora: ");
    int h = lector_hora.LeeEnteroEnRango(0, 23);

    lector_hora.SetTitulo("Introduzca minuto: ");
    int m = lector_hora.LeeEnteroEnRango(0, 59);

    lector_hora.SetTitulo("Introduzca segundo: ");
    int s = lector_hora.LeeEnteroEnRango(0, 59);

    cout << "Hora: " << h << ":" << m << ":" << s << endl;

    // Lectura de un entero mayor o igual que cero
    
    Lector lector_ingreso("Cantidad a ingresar: ");
    int ingreso = lector_ingreso.LeeEnteroMayorOIgual(0);

    cout << "Valor del ingreso = " << ingreso << endl;

    // Lectura de un real
    
    Lector lector_real("Introduzca un numero real: ");
    double real = lector_real.LeeReal();

    cout << "Real leido = " << real << endl;

    // Lectura de un real dentro de un rango
    
    lector_real.SetTitulo("Introduzca una nota (0-10): ");
    double nota = lector_real.LeeRealEnRango(0, 10);

    cout << "Nota: " << nota << endl;

    return 0;
}
