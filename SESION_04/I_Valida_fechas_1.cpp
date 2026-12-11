/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN IV
//
/*	
Escribir un programa que lea una cadena de caracteres que indica una fecha en 
el formato dd/mmm/aaaa e indique, simplemente, si es correcta o no.
*/
/***************************************************************************/

#include <iostream>
#include <string>
#include <cctype>
using namespace std;

int main()
{
    
	// Entrada de datos
	
	string fecha;
    
    cout << "Introduzca una fecha: ";
    cin >> fecha;
    
    // Calculos: vamos comprobando las distintas partes
    // Comprobarmos la longitud
    
    bool longitud_correcta = fecha.length() == 11;

    // Comprobamos separadores
    
    bool separadores_correctos = fecha.at(2) == '/' && fecha.at(6) == '/';

    // Extraemos y comprobamos el día
    
    int dia = stoi(fecha.substr(0, 2));

    bool dia_correcto = dia >= 1 && dia <= 31;

    // Extraemos el mes
    
    string mes = fecha.substr(3, 3);

    // Pasamos las tres letras a mayúsculas
    
    mes.at(0) = toupper(mes.at(0));
    mes.at(1) = toupper(mes.at(1));
    mes.at(2) = toupper(mes.at(2));

    // Comprobamos el mes
    
    bool mes_correcto = mes == "ENE" ||
                        mes == "FEB" ||
                        mes == "MAR" ||
                        mes == "ABR" ||
                        mes == "MAY" ||
                        mes == "JUN" ||
                        mes == "JUL" ||
                        mes == "AGO" ||
                        mes == "SEP" ||
                        mes == "OCT" ||
                        mes == "NOV" ||
                        mes == "DIC";

    // Extraemos y comprobamos el año
    
    int anio = stoi(fecha.substr(7, 4));

    bool anio_correcto = anio >= 1901 && anio <= 2100;

    // Sabemos que la fecha es correcta si todo es correcto
    
    bool fecha_correcta = longitud_correcta &&
                          separadores_correctos &&
                          dia_correcto &&
                          mes_correcto &&
                          anio_correcto;

    // Salida de datos
    
    cout << "Fecha correcta: " << fecha_correcta << endl;

    return 0;
}

