/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN IX
//
/*
Reescriba la solución del ejercicio usando las estructuras de datos y funciones 
propuestas.
1.- Se leerá un número indeterminado de contraseñas (máximo MAX_NUM_PASSWD)
aunque se puede finalizar en cualquier momento escribiendo FIN), Las 
contraseñas leidas se guardarán en el array coleccion_passwds.
2.- Después se validarán las contraseñas guardadas, una a una, y el resultado 
de la validación se guardará en el array coleccion_estados. Al validar la 
contraseña de la posición i del primer array, se guardará en la misma posición 
del segundo array el registro de estado calculado.
3.- Finalmente se mostrarán un listado con todas las contraseñas y el resultado 
de su validación.
*/
/***************************************************************************/

#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// Tipo de dato RegEstado

struct RegEstado {
bool error_longitud;   // Longitud mínima
bool error_minusculas; // Existencia de minúscula
bool error_mayusculas; // Mínimo núm. de mayúsculas
bool error_especiales; // Existencia de carácter especial
bool error_repetidos;  // Caracteres iguales consecutivos
bool todo_ok;          // Resultado global
};

// Declaracion de constantes

const int LONGITUD_MINIMA = 12;
const int MIN_MAYUSCULAS = 2;
const int MIN_MINUSCULAS = 1;
const string CARACTERES_ESPECIALES = "@-*!";

const int MAX_NUM_PASSWD = 50;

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

// Funcion ValidaPasswd
/*
	Recibe la contrasenia que queremos comprobar (string passwd) y recibe por 
	referencia el registro donde se guardaran los resultados (RegEstado &e)
*/

void ValidaPasswd (string passwd, RegEstado & e) {

    e.error_longitud = !LongitudCorrecta(passwd);
    e.error_minusculas = !TieneMinusculas(passwd);
    e.error_mayusculas = !TieneMayusculas(passwd);
    e.error_especiales = !TieneEspeciales(passwd);
    e.error_repetidos = !SinRepeticiones(passwd);

    e.todo_ok = !e.error_longitud && !e.error_minusculas && !e.error_mayusculas 
				&& !e.error_especiales && !e.error_repetidos;
}

// Funcion Mensaje
/*
	Recibe un registro de estado de RegEstado, consulta que errores contiene
	y construye un texto con todos ellos que devuelve.
	Usamos const porque solo queremos consultar el registro, no modificarlo.
*/

string Mensaje (const RegEstado & e) {
	
	string mensaje;
	
	if (e.error_longitud) {
        mensaje += "Error: debe tener al menos ";
        mensaje += to_string(LONGITUD_MINIMA);
        mensaje += " caracteres.\n";
    }

    if (e.error_minusculas) {
        mensaje += "Error: debe contener al menos una letra minuscula.\n";
    }

    if (e.error_mayusculas) {
        mensaje += "Error: debe contener al menos ";
        mensaje += to_string(MIN_MAYUSCULAS);
        mensaje += " letras mayusculas.\n";
    }

    if (e.error_especiales) {
        mensaje += "Error: debe contener algun caracter especial permitido.\n";
    }

    if (e.error_repetidos) {
        mensaje += "Error: no puede repetir un caracter consecutivamente.\n";
    }
	
	return mensaje;
}

// Programa principal

int main() {

    // Declaracion de variables

    string contrasenia;
    
    string coleccion_passwds [MAX_NUM_PASSWD]; // Contraseñas
	RegEstado coleccion_estados [MAX_NUM_PASSWD]; // Estados
	
	int num_passwds = 0; 
	
	bool fin = false;
	
    // Entrada de datos
    
    while (num_passwds < MAX_NUM_PASSWD && !fin) {
	
		cout << "Introduce una contrasenia: ";
		cin >> contrasenia;
		
		if (contrasenia == "FIN") {
			fin = true;
		}
		else {
			coleccion_passwds[num_passwds] = contrasenia;
			num_passwds++;
		}
	}
    
    // Calculos
	// Validamos las contrasenias una por una
	
	for (int i=0; i < num_passwds; i++){
		
		ValidaPasswd(coleccion_passwds[i], coleccion_estados[i]);
	}

    // Salidas
	
	cout << "Nº | CONTRASENIA | GLOBAL | Lon | Min | May | Esp | Rep |" << endl;
	
	for (int i = 0; i < num_passwds; i++) {
	
	    cout << i + 1 << " | " << coleccion_passwds[i] << " |";
	
	    // Resultado global
	
	    if (coleccion_estados[i].todo_ok) {
	        cout << " OK  |";
	    }
	    else {
	        cout << " --  |";
	    }
	
	    // Error de longitud
	
	    if (coleccion_estados[i].error_longitud) {
	        cout << " X  |";
	    }
	    else {
	        cout << "    |";
	    }
	
	    // Error de minusculas
	
	    if (coleccion_estados[i].error_minusculas) {
	        cout << " X  |";
	    }
	    else {
	        cout << "    |";
	    }
	
	    // Error de mayusculas
	
	    if (coleccion_estados[i].error_mayusculas) {
	        cout << " X  |";
	    }
	    else {
	        cout << "    |";
	    }
	
	    // Error de caracteres especiales
	
	    if (coleccion_estados[i].error_especiales) {
	        cout << " X  |";
	    }
	    else {
	        cout << "    |";
	    }
	
	    // Error de repeticion
	
	    if (coleccion_estados[i].error_repetidos) {
	        cout << " X  |";
	    }
	    else {
	        cout << "    |";
	    }
	
	    cout << endl;
	
	    // Mensaje completo, solamente si hay errores
	
	    if (!coleccion_estados[i].todo_ok) {
	        cout << Mensaje(coleccion_estados[i]);
	    }
	}
	
	return 0;

}
