/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN III
//
/*	
Leed desde teclado tres variables correspondientes a un número de horas, 
minutos y segundos, respectivamente. Diseñar un algoritmo que calcule las 
horas, minutos y segundos dentro de su rango correspondiente. Por ejemplo, 
dadas 10 horas, 119 minutos y 280 segundos, debería dar como resultado 12 
horas, 3 minutos y 40 segundos. En el caso de que nos salgan más de 24 horas, 
daremos también los días correspondientes.
*/
/***************************************************************************/

#include <iostream>
using namespace std;

int main ()
{
	// Declaracion de variables
	
	int horas, minutos, segundos;
	
	// Entrada de datos
	
	cout << "Introduzca el numero de horas: " << endl;
	cin >> horas;
	
	cout << "Introduzca el numero de minutos: " << endl;
	cin >> minutos;
	
	cout << "Introduzca el numero de segundos: " << endl;
	cin >> segundos;
	
	// Calculos
	
	// Primero, pasamos todo a segundos
	
	int segundos_total = horas*3600 + minutos*60 + segundos;
	
	// Ahora los volvemos a dividir
	
	int dias = segundos_total / 86400;
	segundos_total = segundos_total % 86400;
	
	horas = segundos_total / 3600;
	segundos_total = segundos_total % 3600;
	
	minutos = segundos_total / 86400;
	segundos_total = segundos_total % 60;
	
	segundos = segundos_total;
	
	// Salida
	
	cout << "El resultado son: " << dias << " dias, " 
	     << horas << " horas, "
	     << minutos << " minutos y "
	     << segundos << " segundos." << endl;
	     
	return 0;
}
