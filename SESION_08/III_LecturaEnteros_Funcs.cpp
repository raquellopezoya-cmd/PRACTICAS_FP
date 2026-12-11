/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN VIII
//
/*
Escribir las siguientes funciones para leer números enteros:
	· LeeEntero: lee y devuelve un dato int.
	· LeeEnteroEnRango: lee y devuelve un dato int en un rango dado.
	· LeeEnteroMayorOIgual: lee y devuelve  un dato int que debe ser mayor
	o igual que referencia.
*/
/***************************************************************************/

#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// Funcion EsEntero
/*
	Comprueba si una cadena representa un numero entero.
	Devuelve true si es correcta y false en caso contrario.
*/

bool EsEntero (string cadena) 
{
	int i = 0;
	bool correcto = true;
	
	if (cadena.length() == 0)
		correcto = false;
	
	else {
		
		if (cadena.at(0) == '+' || cadena.at(0) == '-')
			i = 1;
		
		if (i == cadena.length())
			correcto = false;
		
		while (i < cadena.length() && correcto) {
			
			if (!isdigit(cadena.at(i)))
				correcto = false;
				i++;
		}
	}
	return correcto;
}

// Funcion LeeEntero
/*
	Lee un dato int que se vuelve a pedir hasta que sea correcto.
	Devuelve un dato int.
*/

int LeeEntero (string titulo) {
	
	string cadena;
	int valor;
	
	do {
		cout << titulo;
		getline(cin, cadena);
		
	} while (!EsEntero(cadena));
	
	valor = stoi(cadena);
	
	return valor;	
}

// Funcion LeeEnteroEnRango
/*
	Lee un dato int que se vuelve a pedir hasta que sea un int y esté
	dentro del rango proporcionado.
	Devuelve un dato int.
*/

int LeeEnteroEnRango (string titulo, int menor, int mayor) {
	
	int valor;
	
	do {
		valor = LeeEntero(titulo);
		
	} while (valor < menor || valor > mayor);
	
	return valor;	
}

// Funcion LeeEnteroMayorOIgual
/*
	Lee un dato int que se vuelve a pedir hasta que sea mayor o igual
	que referencia.
	Devuelve un dato int.
*/

int LeeEnteroMayorOIgual (string titulo, int referencia) {
	
	int valor;
	
	do {
		valor = LeeEntero(titulo);
		
	} while (valor < referencia);
	
	return valor;	
}


// Programa Principal

int main () {
	
	// Declaracion de variables
	
	int numero, numero_rango, numero_minimo;
	
	// Calculos
	
	numero = LeeEntero("Introduzca un entero: ");
	
	numero_rango = LeeEnteroEnRango(
			       "Introduzca un entero entre 1 y 10: ", 1, 10);
	
	numero_minimo = LeeEnteroMayorOIgual (
				    "Introduzca un entero mayor o igual que 5: ", 5);
				    
	// Salidas
	
	cout << endl;
	cout << "Entero: " << numero << endl;
	cout << "Entero en rango: " << numero_rango << endl;
	cout << "Entero mayor o igual que la referencia: " << numero_minimo << endl;	
	
	return 0;
}
