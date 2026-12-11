/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN X
//
/*
Se pide ahora la creación de la clase ValidadorContrasenias que nos permita 
crear objetos sobre los que podamos aplicar las operaciones conocidas de este
problema y resuelva el ejercicio indicado usando la nueva clase.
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

// Clase ValidadorContrasenias

class ValidadorContrasenias {
private:
    string passwd;
    string mensaje;

public:
    ValidadorContrasenias(string contrasena) {
        passwd = contrasena;
        mensaje = "";
    }

    string GetPasswd() {
        return passwd;
    }

    void SetPasswd(string contrasena) {
        passwd = contrasena;
        mensaje = "";
    }

    string GetMensaje() {
        return mensaje;
    }

    bool LongitudCorrecta() {
        if (passwd.length() >= LONGITUD_MINIMA) {
            return true;
        }
        else {
            mensaje += "Error: debe tener al menos ";
            mensaje += to_string(LONGITUD_MINIMA);
            mensaje += " caracteres.\n";
            return false;
        }
    }

    bool TieneMinusculas() {
        int minusculas = 0;

        for (int i = 0; i < passwd.length(); i++) {
            if (isalpha(passwd.at(i)) &&
                tolower(passwd.at(i)) == passwd.at(i)) {
                minusculas++;
            }
        }

        if (minusculas >= MIN_MINUSCULAS) {
            return true;
        }
        else {
            mensaje += "Error: debe contener al menos una letra minuscula.\n";
            return false;
        }
    }

    bool TieneMayusculas() {
        int mayusculas = 0;

        for (int i = 0; i < passwd.length(); i++) {
            if (isalpha(passwd.at(i)) &&
                toupper(passwd.at(i)) == passwd.at(i)) {
                mayusculas++;
            }
        }

        if (mayusculas >= MIN_MAYUSCULAS) {
            return true;
        }
        else {
            mensaje += "Error: debe contener al menos ";
            mensaje += to_string(MIN_MAYUSCULAS);
            mensaje += " letras mayusculas.\n";
            return false;
        }
    }

    bool TieneEspeciales() {
        bool especial_ok = false;

        for (int i = 0; i < passwd.length(); i++) {
            for (int j = 0; j < CARACTERES_ESPECIALES.length(); j++) {
                if (passwd.at(i) == CARACTERES_ESPECIALES.at(j)) {
                    especial_ok = true;
                }
            }
        }

        if (especial_ok) {
            return true;
        }
        else {
         mensaje += "Error: debe contener algun caracter especial permitido.\n";
            return false;
        }
    }

    bool SinRepeticiones() {
        bool repeticion_ok = true;

        for (int i = 1; i < passwd.length(); i++) {
            if (passwd.at(i) == passwd.at(i - 1)) {
                repeticion_ok = false;
            }
        }

        if (repeticion_ok) {
            return true;
        }
        else {
           mensaje += "Error: no puede repetir un caracter consecutivamente.\n";
            return false;
        }
    }

    bool ContrasenaValida() {
        mensaje.clear();

        bool longitud_ok = LongitudCorrecta();
        bool minusculas_ok = TieneMinusculas();
        bool mayusculas_ok = TieneMayusculas();
        bool especial_ok = TieneEspeciales();
        bool repeticion_ok = SinRepeticiones();

        return longitud_ok && minusculas_ok && mayusculas_ok &&
               especial_ok && repeticion_ok;
    }
};

// Programa principal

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

        ValidadorContrasenias validador(contrasena);

        if (validador.ContrasenaValida()) {
            cout << "Contrasena valida. Registro correcto." << endl;
            registro_correcto = true;
        }
        else {
            cout << "Contrasena no valida." << endl;
            cout << validador.GetMensaje();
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
