/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN IV
//
/*	
Escriba un programa que lea un número entero positivo (original) y construya
otro a partir de él (nuevo) intercambiando la primera y la última cifra. 
Después indicará si la primera cifra de original es igual, mayor o menor que 
que la última del mismo valor.
*/
/***************************************************************************/

#include <iostream>
using namespace std;

int main()
{
	// Declaracion de variables
	
	int original;
    string cadena;
    string cadena_nueva;
    int nuevo;
    
    // Entrada de datos
    
     cout << "Introduzca un numero entero positivo: ";
    cin >> original;
    
    // Calculos
    // Primero intercambiamos las cifras
    
    cadena = to_string(original);

    cadena_nueva = cadena.substr(cadena.length() - 1, 1)
                 + cadena.substr(1, cadena.length() - 2)
                 + cadena.substr(0, 1);

    nuevo = stoi(cadena_nueva);	
	
	// Ahora comprobamos si la primera cifra es mayor, menor o igual
	
	bool primera_mayor = original > nuevo;
    bool primera_menor = original < nuevo;
    bool primera_igual = original == nuevo;
    
    // Salidas
    
    cout << "Original: " << original << endl;
    cout << "Nuevo: " << nuevo << endl;

    cout << "Primera cifra mayor que la ultima: "
         << primera_mayor << endl;

    cout << "Primera cifra menor que la ultima: "
         << primera_menor << endl;

    cout << "Primera cifra igual a la ultima: "
         << primera_igual << endl;

    return 0;
}
