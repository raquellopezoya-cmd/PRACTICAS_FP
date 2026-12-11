/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN VII
//
/*
Para darnos de alta en un sistema informático, tenemos que registrar una 
contraseña. La contraseña será aceptada solo si cumple con todas las 
restricciones especificadas a continuación:
a) Longitud: La contraseña debe tener al menos doce caracteres.
b) Contenido: la contraseña debe incluir, al menos a) una letra minúscula
b) dos letras mayúsculas
c) algún carácter especial de una lista de caracteres permitidos.
c) Repetición: No puede contener el mismo carácter repetido consecutivamente
dos o más veces.
Escriba un programa que solicite al usuario una contraseña y la valide. Si la 
contraseña es válida se mostrará un mensaje de éxito. Si no lo fuera, se 
informará al usuario de todos los errores detectados en la contraseña 
introducida y se volverá a pedir la contraseña. 
*/
/***************************************************************************/

#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// Declaracion de constantes

const int LONGITUD_MINIMA = 12;
const int MIN_MAYUSCULAS = 2;
const int MIN_MINUSCULAS = 1;
const int MAX_INTENTOS = 3;
const string CARACTERES_ESPECIALES = "@-*!";

// Funciones Auxiliares

// Funcion para comprobar la longitud

bool LongitudCorrecta(string contrasena) {
	
    return contrasena.length() >= LONGITUD_MINIMA;
}

// Funcion para comprobar las letras minusculas

bool TieneMinusculas(string contrasena) {
	
    int minusculas = 0;

    for (int i = 0; i < contrasena.length(); i++) {
        if (isalpha(contrasena.at(i)) &&
            tolower(contrasena.at(i)) == contrasena.at(i)) {
            minusculas++;
        }
    }

    return minusculas >= MIN_MINUSCULAS;
}

// Funcion para comprobar las letras mayusculas

bool TieneMayusculas(string contrasena) {
	
    int mayusculas = 0;

    for (int i = 0; i < contrasena.length(); i++) {
        if (isalpha(contrasena.at(i)) &&
            toupper(contrasena.at(i)) == contrasena.at(i)) {
            mayusculas++;
        }
    }

    return mayusculas >= MIN_MAYUSCULAS;
}

// Funcion para comprobar los caracteres especiales

bool TieneEspeciales(string contrasena) {
	
    bool especial_ok = false;

    for (int i = 0; i < contrasena.length(); i++) {
        for (int j = 0; j < CARACTERES_ESPECIALES.length(); j++) {
            if (contrasena.at(i) == CARACTERES_ESPECIALES.at(j)) {
                especial_ok = true;
            }
        }
    }

    return especial_ok;
}

// Funcion para comprobar que no haya repeticiones consecutivas

bool SinRepeticiones(string contrasena) {
	
    bool repeticion_ok = true;

    for (int i = 1; i < contrasena.length(); i++) {
        if (contrasena.at(i) == contrasena.at(i - 1)) {
            repeticion_ok = false;
        }
    }

    return repeticion_ok;
}

// Funcion para comprobar todas las restricciones

bool ContrasenaValida(string contrasena) {
	
    bool longitud_ok;
    bool minusculas_ok;
    bool mayusculas_ok;
    bool especial_ok;
    bool repeticion_ok;

    longitud_ok = LongitudCorrecta(contrasena);
    minusculas_ok = TieneMinusculas(contrasena);
    mayusculas_ok = TieneMayusculas(contrasena);
    especial_ok = TieneEspeciales(contrasena);
    repeticion_ok = SinRepeticiones(contrasena);

    return longitud_ok && minusculas_ok && mayusculas_ok &&
           especial_ok && repeticion_ok;
}

// Funcion para mostrar todos los errores

void MostrarErrores(string contrasena) {
	
    if (!LongitudCorrecta(contrasena)) {
        cout << "Error: debe tener al menos "
             << LONGITUD_MINIMA << " caracteres." << endl;
    }

    if (!TieneMinusculas(contrasena)) {
        cout << "Error: debe contener al menos una letra minuscula."
             << endl;
    }

    if (!TieneMayusculas(contrasena)) {
        cout << "Error: debe contener al menos "
             << MIN_MAYUSCULAS << " letras mayusculas." << endl;
    }

    if (!TieneEspeciales(contrasena)) {
        cout << "Error: debe contener algun caracter especial permitido."
             << endl;
    }

    if (!SinRepeticiones(contrasena)) {
        cout << "Error: no puede repetir un caracter consecutivamente."
             << endl;
    }
}

// Programa Principal

int main() {
	
    // Declaracion de variables

    string contrasena;
    int intentos = 0;
    bool registro_correcto = false;

    // Entrada de datos y validacion

    while (intentos < MAX_INTENTOS && !registro_correcto) {

        cout << "Introduzca una contrasena: ";
        cin >> contrasena;

        intentos++;

        if (ContrasenaValida(contrasena)) {
            cout << "Contrasena valida. Registro correcto." << endl;
            registro_correcto = true;
        }
        else {
            cout << "Contrasena no valida." << endl;
            MostrarErrores(contrasena);
        }

        cout << endl;
    }

    // Salida

    if (registro_correcto) {
        cout << "Contrasena registrada: " << contrasena << endl;
    }
    else {
        cout << "Registro finalizado sin exito." << endl;
    }

    cout << "Numero de intentos: " << intentos << endl;

    return 0;
}
