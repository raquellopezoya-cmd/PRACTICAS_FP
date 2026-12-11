/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN III
//
/*	
Escribir un programa para una caja que lea el total a pagar y la cantidad 
pagada e indique el número de monedas de 2 euros, 1 euro, 50 céntimos, 20 
céntimos, 10 céntimos, 5 céntimos, 2 céntimos y 1 céntimo que se deben dar 
de cambio. Se indicará el menor número de monedas de cada clase.
*/
/***************************************************************************/

#include <iostream>
#include <cmath>
using namespace std;

int main()
{
	// Declaracion de variables
	
	double total_pagar;
	double cantidad_pagada;
	
	// Entrada de datos
	
	cout << "Introduzca el total a pagar: ";
	cin >> total_pagar;
	
	cout << "Introduzca la cantidad pagada: ";
	cin >> cantidad_pagada;
	
	// Calculos
	
	// Redondeamos a dos decimales 
	
	total_pagar = round(total_pagar * 100) / 100;
	cantidad_pagada = round(cantidad_pagada * 100) / 100;
	
	double cambio = cantidad_pagada - total_pagar;
	
	// Convertimos los euros a centimos
	
	int total_centimos = round(cambio*100);
	
	// Hacemos el reparto de monedas
	
	int euros_2 = total_centimos / 200;
	total_centimos = total_centimos % 200;
	
	int euros_1 = total_centimos / 100;
	total_centimos = total_centimos % 100;
	
	int centimos_50 = total_centimos / 50;
	total_centimos = total_centimos % 50;
	
	int centimos_20 = total_centimos / 20;
	total_centimos = total_centimos % 20;
	
	int centimos_10 = total_centimos / 10;
	total_centimos = total_centimos % 10;
	
	int centimos_5 = total_centimos / 5;
	total_centimos = total_centimos % 5;
	
	int centimos_2 = total_centimos / 2;
	total_centimos = total_centimos % 2;
	
	int centimos_1 = total_centimos;
	
	// Salidas
	
	cout << "La cantidad a devolver es de " << cambio << " euros." << endl; 
	
	cout << "Se devolveran: " << euros_2 << " monedas de 2 euros, " 
		 << euros_1 << " monedas de 1 euro, "
		 << centimos_50 << " monedas de 50 centimos, " 
		 << centimos_20 << " monedas de 20 centimos, " 
		 << centimos_10 << " monedas de 10 centimos, " 
		 << centimos_5 << " monedas de 5 centimos, " 
		 << centimos_2 << " monedas de 2 centimos y " 
		 << centimos_1 << " monedas de 1 centimo." << endl; 
	
	
	return 0;
}
