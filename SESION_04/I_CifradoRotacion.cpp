/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN IV
//
/*	
Construya un programa que lea un entero representando la clave y un carácter 
(supondremos que se introduce correctamente una letra mayúscula del alfabeto 
inglés). El programa codificará el carácter según la clave introducida y lo 
mostrará por pantalla.
*/
/***************************************************************************/

#include <iostream>
using namespace std;

int main()
{
	// Declaración de variables
	
	int clave;
	char letra_inicio, letra_cifrada;
	
	// Entrada de datos
	
	cout << "Introduzca una clave: ";
	cin >> clave;
	
	cout << "Introduzca una letra mayuscula: ";
	cin >> letra_inicio;
	
	// Calculos
	// Primero convertimos temporalmente la letra en una posicion entre 0 y 25
	// Luego le sumamos la clave y desacemos la conversion anterior
	// Para que en el 26 vuelva a la posicion 0 hacemos el resto
	
	letra_cifrada = 'A' + (letra_inicio - 'A' + clave) % 26;
	
	// Salida
	
	cout << "La letra cifrada es: " << letra_cifrada;
	
	return 0;
}
