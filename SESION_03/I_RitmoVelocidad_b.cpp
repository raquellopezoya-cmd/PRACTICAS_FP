/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN III
//
/*	
En atletismo se expresa la rapidez de un atleta en términos de ritmo (minutos 
y segundos por kilómetro) más que en unidades de velocidad (kilómetros 
por hora).
Escribid dos programas para convertir entre estas dos medidas:
a) El primero leerá el ritmo (minutos y segundos, por separado) y mostrará 
la velocidad (kilómetros por hora).
b) El segundo leerá la velocidad (kilómetros por hora) y mostrará el ritmo 
(minutos y segundos).
*/
/***************************************************************************/

#include <iostream>
using namespace std;

int main()
{
	// Declaracion de variables
	
	double kilometros_hora;
	
	// Entrada de datos
	
	cout << "Introduzca los kilometros por hora: ";
	cin >> kilometros_hora;
	
	// Calculos
	
	// Pasamos los kilometros hora a segundos por kilometro
	
	double segundos_total = 3600.0 / kilometros_hora; 
	
	// Separamos los minutos y segundos
	
	int minutos = segundos_total / 60; 
	int segundos = segundos_total - minutos * 60;
	
	// Salida
	
	cout << "El ritmo es de " << minutos << " minutos y "
		 << segundos << " segundos por kilometro." << endl;
		 
	return 0;	
}
