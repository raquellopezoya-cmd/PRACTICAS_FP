/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN VI
//
/*
La sucesión de Collatz a partir de cualquier número entero positivo n es una 
secuencia en la que cada nuevo término de la sucesión se genera a partir del 
anterior de acuerdo a la siguiente regla:
	• Si el número es par, se divide entre 2.
	• Si el número es impar, se multiplica por 3 y se suma 1.
La conjetura de Collatz establece que esta sucesión termina siempre en 1.
NOTA: Si el usuario introduce una base inválida el programa volverá a pedirla 
hasta que se proporcione un valor correcto.
*/
/***************************************************************************/

#include <iostream>
#include <string>
using namespace std;

int main() 
{
	// Declaracion de variables y constantes
	
	int n;
	int base;
	int longitud = 1;
	string secuencia;
	
	// Entrada de datos y validacion
	
	do {
		cout << "Introduzca una base: ";
		cin >> n;
	} while (n <= 0);
	
	// Calculos
	
	base = n;
	
	secuencia = to_string(n);
	
	while (n != 1) {
		
		if (n % 2 == 0) {
			n = (n / 2);
		}
		else {
			n = ((n * 3) + 1);
		}
		
		secuencia = secuencia + ", " + to_string(n);
		
		longitud++;
	}
	
	// Salida
	
	cout << "Calculando secuencia de Collatz con base " << base << endl;

    cout << "Collatz (" << base << ") = { " << secuencia << " }. Longitud = "
         << longitud << endl;
	
	return 0;
}
