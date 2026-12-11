/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN VI
//
/*
La contraseña será aceptada solo si cumple con todas las restricciones 
especificadas a continuación:
a) Longitud: La contraseña debe tener al menos doce caracteres.
b) Contenido: 
	a) la contraseña debe incluir, al menos, dos letras mayúsculas 
	b) la contraseña contendrá algún carácter especial de una lista de 
	caracteres permitidos (@, -, *, !, etc.) especificados en un dato string.
c) Repetición: No puede contener el mismo carácter repetido consecutivamente
dos o más veces.
Ampliar la solución del ejercicio 102 de esta misma Relación de Problemas de 
manera que el programa permita al usuario un máximo de tres intentos para 
introducir una contraseña válida.
*/
/***************************************************************************/

#include <iostream>
#include <string>
#include <cctype>
using namespace std;

int main() 
{
	// Declaracion de constantes y variables
	
	const int LONGITUD_MINIMA = 12;
    const int MAX_INTENTOS = 3;
    const int MIN_MAYUSCULAS = 2;
    const string CARACTERES_ESPECIALES = "@-*!";

    string contrasena;
    int intentos = 0;
    int mayusculas;

    bool longitud_ok;
    bool mayusculas_ok;
    bool especial_ok;
    bool repeticion_ok;
    bool contrasena_valida;
    bool registro_correcto = false;
    bool caracter_especial;
	
	// Entrada de datos y validacion

    while (intentos < MAX_INTENTOS && !registro_correcto) {

        cout << "Introduzca una contrasena: ";
        cin >> contrasena;

        intentos++;

        // Inicializamos las variables de validacion

        longitud_ok = (contrasena.length() >= LONGITUD_MINIMA);
        mayusculas = 0;
        especial_ok = false;
        repeticion_ok = true;

        // Comprobamos el contenido de la contrasena

        for (int i = 0; i < contrasena.length(); i++) {

            // Contamos las letras mayusculas

            if (isalpha(contrasena.at(i)) && 
			    toupper(contrasena.at(i)) == contrasena.at(i)) {
                mayusculas++;
            }

            // Comprobamos los caracteres especiales permitidos

            for (int j = 0; j < CARACTERES_ESPECIALES.length(); j++) {
                if (contrasena.at(i) == CARACTERES_ESPECIALES.at(j)) {
                    especial_ok = true;
                }
            }

            // Comprobamos que no haya caracteres consecutivos iguales

            if (i > 0) {
                if (contrasena.at(i) == contrasena.at(i - 1)) {
                    repeticion_ok = false;
                }
            }
        }

        mayusculas_ok = (mayusculas >= MIN_MAYUSCULAS);

        contrasena_valida = longitud_ok && mayusculas_ok &&
                            especial_ok && repeticion_ok;

        // Salidas de la validacion

        if (contrasena_valida) {
            cout << "Contrasena valida. Registro correcto." << endl;
            registro_correcto = true;
        }
        else {
            cout << "Contrasena no valida." << endl;

            if (!longitud_ok) {
                cout << "Error: debe tener al menos "
                     << LONGITUD_MINIMA << " caracteres." << endl;
            }

            if (!mayusculas_ok) {
                cout << "Error: debe contener al menos "
                     << MIN_MAYUSCULAS << " letras mayusculas." << endl;
            }

            if (!especial_ok) {
                cout << "Error: debe contener algun caracter especial."
                     << endl;
            }

            if (!repeticion_ok) {
                cout << "Error: no puede repetir un caracter consecutivamente."
                     << endl;
            }
        }

        cout << endl;
    }

    // Salidas

    if (!registro_correcto) {
        cout << "Registro finalizado sin exito." << endl;
    }
    else {
        cout << "Contrasena registrada: " << contrasena << endl;
    }

    cout << "Numero de intentos: " << intentos << endl;

    return 0;
}
