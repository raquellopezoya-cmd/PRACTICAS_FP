/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN IX
//
/*
Reescriba la solución del ejercicio usando las nuevas estructuras de datos.
1.- Se leerá un número indeterminado de contraseñas (máximo MAX_NUM_PASSWD)
aunque se puede finalizar en cualquier momento escribiendo FIN, Las contraseñas 
leidas se guardarán en el array coleccion_InfoPasswd (campo passwd).
2.- Después se validarán las contraseñas guardadas, una a una. Al validar
una contraseña: 
	a) si es correcta se guarda POS_EXITO en el campo pos_mensaje_error 
	b) si no es correcta se guarda el mensaje de error adecuado en el array 
	coleccion_mensajes y la posición del mensaje de error en ese array se 
	guaradará en el campo pos_mensaje_error.
3.- Finalmente se mostrarán un listado con todas las contraseñas y el resultado 
de su validación.
El primer vector actúa de índice hacia el segundo.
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

const int MAX_NUM_PASSWD = 50;

const int POS_EXITO = -1; // Posición imposible

// Tipo de dato InfoPasswd

struct InfoPasswd {
	string passwd; // Contraseña
	int pos_mensaje_error; // Posición del mensaje de error
						   // en "coleccion_mensajes"
};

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

    string contrasenia;
    string mensaje;
    
    InfoPasswd coleccion_InfoPasswds [MAX_NUM_PASSWD]; // Contraseñas
	string coleccion_mensajes [MAX_NUM_PASSWD]; // Mensajes
	
	int num_passwds = 0; // Numero de contraseñas y mensajes 
					     // guardados en los dos arrays
	int num_mensajes = 0;
	
	bool fin = false;
	
    // Entrada de datos
    
    while (num_passwds < MAX_NUM_PASSWD && !fin) {
	
		cout << "Introduce una contrasenia: ";
		cin >> contrasenia;
		
		if (contrasenia == "FIN") {
			fin = true;
		}
		else {
			coleccion_InfoPasswds[num_passwds].passwd = contrasenia;
			num_passwds++;
		}
	}
    
    // Calculos
	// Validamos las contrasenias una por una
	
	for (int i=0; i < num_passwds; i++){
		
		if (ValidaPasswd(coleccion_InfoPasswds[i].passwd, mensaje)) {
		
			coleccion_InfoPasswds[i].pos_mensaje_error = POS_EXITO;
		}
		else {
			
			coleccion_mensajes[num_mensajes] = mensaje;
	    	coleccion_InfoPasswds[i].pos_mensaje_error = num_mensajes;
	
	    	num_mensajes++;
		}
	}

    // Salidas

	for (int i=0; i < num_passwds; i++) {
		
		cout << "Contrasenia: " << coleccion_InfoPasswds[i].passwd << endl;
		
		if (coleccion_InfoPasswds[i].pos_mensaje_error == POS_EXITO) {
			
			cout << "Contrasenia valida" << endl;
		}
		else {
		cout << coleccion_mensajes[coleccion_InfoPasswds[i].pos_mensaje_error];
		}
	}
    return 0;
}
