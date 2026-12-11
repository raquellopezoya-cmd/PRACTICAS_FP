/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN IV
//
/*	
Escribir un programa que lea una cadena de caracteres que indica una fecha en 
el formato dd/mm/aaaa e indique, simplemente, si es correcta o no
*/
/***************************************************************************/

#include <iostream>
#include <string>
using namespace std;

int main()
{
    // Declaracion de variables y entrada de datos
	
	string fecha;

    cout << "Introduzca una fecha: ";
    cin >> fecha;

    // Calculos
	// Comprobamos la longitud
    bool longitud_correcta = fecha.length() == 10;

    // Comprobamos separadores
    bool separadores_correctos = fecha.at(2) == '/' &&
                                 fecha.at(5) == '/';

    // Extraemos y comprobamos el día
    int dia = stoi(fecha.substr(0, 2));

    bool dia_correcto = dia >= 1 && dia <= 31;

    // Extraemos y comprobamos el mes
    int mes = stoi(fecha.substr(3, 2));

    bool mes_correcto = mes >= 1 && mes <= 12;

    // Extraemos y comprobamos el año
    int anio = stoi(fecha.substr(6, 4));

    bool anio_correcto = anio >= 1901 && anio <= 2100;

    // Comprobamos la fecha completa
    bool fecha_correcta = longitud_correcta &&
                          separadores_correctos &&
                          dia_correcto &&
                          mes_correcto &&
                          anio_correcto;

	// Salida
	
    cout << "Fecha correcta: " << fecha_correcta << endl;

    return 0;
}
