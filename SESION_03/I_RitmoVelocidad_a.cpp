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
	// Declaracion de datos
	
	int minutos_ritmo, segundos_ritmo;
	
	// Entrada de datos
	
	cout << "Introduzca los minutos: ";
	cin >> minutos_ritmo;
	
	cout << "Introduzca los segundos: ";
	cin >> segundos_ritmo;
	
	// Calculos
	
	// Primero pasamos todo a segundos
	
	int segundos_total = minutos_ritmo * 60 + segundos_ritmo;
	
	// Calculamos la velocidad en kilometros por hora
	
	double velocidad = 3600.0 / segundos_total;
	
	// Salida
	
	cout << "La velocidad es de " << velocidad << " kilometros hora" << endl;
	
	return 0;
}
