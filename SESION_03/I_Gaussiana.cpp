/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN III
//
/*	
Realizar un programa que lea los coeficientes reales µ y s de una función 
gaussiana. A continuación el programa leerá un valor de abscisa x y se 
imprimirá el valor que toma la función en x.
*/

#include <iostream>
#include <cmath>
using namespace std;

int main()
{
	// Declaracion de variables
	
	double esperanza;
	double desviacion_tipica;
	double abcisa_x;
	
	const double PI = asin(0.5)*6;
	
	// Entrada de datos
	
	cout << "Introduzca la esperanza o media: ";
	cin >> esperanza;
	
	cout << "Introduzca la desviacion tipica: ";
	cin >> desviacion_tipica;
	
	cout << "Introduzca el valor de la abcisa: ";
	cin >> abcisa_x;
	
	// Calculos
	
	double calculo_a = 1 / (desviacion_tipica * sqrt(2*PI));
	
	double resta = (abcisa_x - esperanza) / desviacion_tipica;
	
	double calculo_b = (-0.5) * pow (resta, 2);
	
	double gaussiana = calculo_a * exp (calculo_b);
	
	// Salida
	
	cout << "El valor de la funcion gaussiana en x es: " << gaussiana << endl;
	
	return 0;
}

/***************************************************************************/
