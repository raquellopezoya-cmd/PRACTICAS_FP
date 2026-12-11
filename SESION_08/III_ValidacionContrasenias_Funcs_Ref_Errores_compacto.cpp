/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN VIII
//
/*
Reescriba la función de validación para que, mediante una referencia, obtenga 
el mensaje de error adecuado.
La función de validación tendrá el prototipo:
bool ValidaPasswd (string passwd, string & mensaje);
donde passwd es un string que contiene la contraseña que se va a comprobar
y mensaje es una referencia que accede a un string que contendrá, al finalizar 
la ejecución de la función, el mensaje asociado al resultado de la validación.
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

// Funciones auxiliares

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

// Funcion para validar la contraseña y obtener el mensaje de error

bool ValidaPasswd(string passwd, string & mensaje) {

    bool longitud_ok;
    bool minusculas_ok;
    bool mayusculas_ok;
    bool especial_ok;
    bool repeticion_ok;
    bool passwd_ok;

    // Comprobar todas las condiciones

    longitud_ok = LongitudCorrecta(passwd);
    minusculas_ok = TieneMinusculas(passwd);
    mayusculas_ok = TieneMayusculas(passwd);
    especial_ok = TieneEspeciales(passwd);
    repeticion_ok = SinRepeticiones(passwd);

    // Calcular la validez de la contraseña

    passwd_ok = longitud_ok && minusculas_ok && mayusculas_ok &&
                especial_ok && repeticion_ok;

    // Limpiar el mensaje anterior

    mensaje.clear();

    // Obtener todos los mensajes de error

    if (!longitud_ok) {
        mensaje += "Error: debe tener al menos ";
        mensaje += to_string(LONGITUD_MINIMA);
        mensaje += " caracteres.\n";
    }

    if (!minusculas_ok) {
        mensaje += "Error: debe contener al menos una letra minuscula.\n";
    }

    if (!mayusculas_ok) {
        mensaje += "Error: debe contener al menos ";
        mensaje += to_string(MIN_MAYUSCULAS);
        mensaje += " letras mayusculas.\n";
    }

    if (!especial_ok) {
        mensaje += "Error: debe contener algun caracter especial permitido.\n";
    }

    if (!repeticion_ok) {
        mensaje += "Error: no puede repetir un caracter consecutivamente.\n";
    }

    return passwd_ok;
}

// Programa principal

int main() {

    // Declaracion de variables

    string contrasena;
    string mensaje;

    int intentos = 0;
    bool registro_correcto = false;
    bool passwd_ok;

    // Entrada de datos y validacion

    while (intentos < MAX_INTENTOS && !registro_correcto) {

        cout << "Introduzca una contrasena: ";
        cin >> contrasena;

        intentos++;

        passwd_ok = ValidaPasswd(contrasena, mensaje);

        if (passwd_ok) {
            cout << "Contrasena valida. Registro correcto." << endl;
            registro_correcto = true;
        }
        else {
            cout << "Contrasena no valida." << endl;
            cout << mensaje;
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
