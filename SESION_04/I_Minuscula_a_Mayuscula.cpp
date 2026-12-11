/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN IV
//
/*	
Escribir un programa que lea un carácter (supondremos que el usuario introduce 
una minúscula), lo pase a mayúscula y lo imprima en pantalla.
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
	
	cout << "Introduzca una letra minuscula: ";
	cin >> letra_minuscula;
	
	// Calculos
	// Sabemos que en la tabla ASCII, entre una letra y su mayuscula 
	// hay 32 posiciones: a - A = 97 - 65 = 32
	
	letra_mayuscula = letra_minuscula - posicion;	
	
	// Salida
	
	cout << "La letra en mayuscula es: " << letra_mayuscula << endl;
	
	return 0;
}
