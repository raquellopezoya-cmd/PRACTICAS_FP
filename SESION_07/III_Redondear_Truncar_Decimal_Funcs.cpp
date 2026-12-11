/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN VII
//
/*
Defina la función Redondea para calcular un número real aproximado a un número
de cifras decimales dado.
Defina la función Trunca para truncar un número real usando un número de cifras
decimales dado.
En la implementación de estas funciones, necesitará calcular potencias enteras. 
Para ello, use la función Potencia del ejercicio 2.
*/
/***************************************************************************/

#include <iostream>
using namespace std;

double Potencia(double x, int n) {
	
    double resultado = 1;
    int exponente;

    if (n < 0) {
        exponente = -n;
    }
    else {
        exponente = n;
    }

    for (int i = 0; i < exponente; i++) {
        resultado = resultado * x;
    }

    if (n < 0) {
        resultado = 1 / resultado;
    }

    return resultado;	
}

double Redondea(double numero, int decimales)
{
    double factor = Potencia(10, decimales);
    double resultado;

    if (numero >= 0) {
        resultado = int(numero * factor + 0.5);
    }
    else {
        resultado = int(numero * factor - 0.5);
    }

    resultado = resultado / factor;

    return resultado;
}

double Trunca(double numero, int decimales)
{
    double factor = Potencia(10, decimales);
    double resultado;

    resultado = int(numero * factor);
    resultado = resultado / factor;

    return resultado;
}

int main() {
	
	// Declaracion de variables
	
	double numero;
	double resultado_redondeo, resultado_truncamiento;
	int decimales;	
	
	// Entrada de datos
	
	cout << "Introduzca un numero: ";
	cin >> numero;
	
	cout << "Introduzca el numero de cifras: ";
	cin >> decimales;
	
	// Calculos
	
	resultado_redondeo = Redondea(numero, decimales);
    resultado_truncamiento = Trunca(numero, decimales);	
	
	// Salida de datos
	
	cout << "El numero introducido es: " << numero << endl;
	cout << "El numero reondenado a " << decimales 
	     << " decimales es: " << resultado_redondeo << endl;
	cout << "El numero truncado a " << decimales 
	     << " decimales es: " << resultado_truncamiento << endl;
	
	return 0;
}
