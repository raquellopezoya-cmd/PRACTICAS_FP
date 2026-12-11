/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN IV
//
/*	
Escribir otro programa que lea un carácter (supondremos que el usuario 
introduce una mayúscula), lo pase a minúscula y lo imprima en pantalla.
*/
/***************************************************************************/

#include <iostream>
using namespace std;

int main()
{
	// Declaracion de variables
	
	char letra_minuscula, letra_mayuscula;
	const int posicion = 32;
	
	// Entrada de datos
	
	cout << "Introduzca una letra mayuscula: ";
	cin >> letra_mayuscula;
	
	// Calculos
	// Sabemos que en la tabla ASCII, entre una letra y su mayuscula 
	// hay 32 posiciones: a - A = 97 - 65 = 32
	
	letra_minuscula = letra_mayuscula + posicion;
	
	// Salida
	
	cout << "La letra en minuscula es: " << letra_minuscula << endl;
	
	return 0;
}
