/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN III
//
/*	
Escribir un programa que lea un valor binario y muestre su valor decimal.
Nota: Escriba el programa suponiendo que el número leído tiene 4 cifras 
binarias únicamente.
*/

#include <iostream>
#include <cmath>
using namespace std;

int main() 
{
	// Declaracion de variables
	
	int numero_binario;
	int digito_1, digito_2, digito_3, digito_4;
	
	// Entrada de datos
	
	cout << "Introduzca un numero en binario: ";
	cin >> numero_binario;
	
	// Calculos
	
	digito_1 = numero_binario % 10;
	numero_binario = numero_binario / 10;
	
	digito_2 = numero_binario % 10;
	numero_binario = numero_binario / 10;
	
	digito_3 = numero_binario % 10;
	numero_binario = numero_binario / 10;
	
	digito_4 = numero_binario;
	
	int numero_decimal = (digito_1 * pow(2,0)) + (digito_2 * pow(2,1)) +
						 (digito_3 * pow(2,2)) + (digito_4 * pow(2,3));
						 
	// Salida
	
	cout << "El numero en decimal es: " << numero_decimal;
	
	return 0;
}

/***************************************************************************/
