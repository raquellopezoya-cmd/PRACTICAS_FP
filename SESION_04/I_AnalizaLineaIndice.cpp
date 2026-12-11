/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN IV
//
/*	
En este ejercicio se va a procesar el contenido de una cadena de caracteres 
extrayendo sus componentes.
	un número que indica la sección.
	un número que indica la subsección
	un número que indica la subsubsección
	un separador
	una serie de 40 caracteres que contiene el título 
	un número que indica la página
*/
/***************************************************************************/

#include <iostream>
#include <string>
using namespace std;

int main()
{
	// Declaracion de variables
	
	string cadena;
	string seccion, subseccion, subsubseccion, pagina, titulo;
	string linea_procesada;
	
	// Entrada de datos
	
	cout << "Introduzca una cadena: ";
	getline(cin, cadena);
	
	// Calculos
	/* Sabemos las posiciones donde empieza cada parte de la cadena:
			- seccion: 0-2
			- subseccion: 3-5
			- subsubseccion: 6-8
			- separador: 9
			- titulo: 10-49
			- pagina: 50-53
		Así que usamos substr para dividirla.
	*/
	
	seccion = cadena.substr(0,3);
	subseccion = cadena.substr(3,3);
	subsubseccion = cadena.substr(6,3);
	
	titulo = cadena.substr(10,40);
	pagina = cadena.substr(50,4);
	
	linea_procesada = seccion + "." + subseccion + "." + 
					  subsubseccion + ". " + pagina + titulo;
	
	// Salida
	
	cout << "Componentes: " << endl
		 << "    Seccion........|" << seccion << "|" << endl
		 << "    Subseccion.....|" << subseccion << "|" << endl
		 << "    Subsubseccion..|" << subsubseccion << "|" << endl
		 << "    Pagina.........|" << pagina << "|" << endl
		 << "    Titulo.........|" << titulo << "|" << endl;
	
	cout << "Linea procesada: " << linea_procesada;
	
	return 0;
}
