/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN III
//
/*	
Se quiere construir un programa que lea un número real r y un número entero n y
trunque r a tantas cifras decimales como indique n. El resultado debe guardarse
en una variable diferente. La única función que puede usar de cmath es pow.
*/

#include <iostream>
#include <cmath>
using namespace std;

int main()
{
	// Declaracion de variables
	
	double r;
	int n;
	
	// Entrada de datos
	
	cout << "Introduzca un numero (real): ";
	cin >> r;
	
	cout << "Introduzca un numero (entero): ";
	cin >> n;
	
	// Calculos
	// Multiplicamos el numero por 10^n y lo pasamos a entero
	
	int numero_1 = r * pow(10,n);
	
	// Dividimos el numero por 10^n
	
	double numero_2 = numero_1 / pow(10,n);
	
	// Salida 
	
	cout << "El numero truncado " << n << " cifras es: " << numero_2 << endl;
	
	return 0;
}

/***************************************************************************/
