/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN IX
//
/*
Declarar un array de datos int con TOPE casillas. Rellenar el array de la 
siguiente manera: se lee una serie indeterminada de números enteros positivos 
y se termina 
	a) cuando se introduce FIN 
	b) cuando no haya más casillas disponibles.
Calcular el valor medio de los valores introducidos.
Informar si los datos introducidos están ordenados, y si lo están si el orden 
es creciente o decreciente.
Finalmente, si los datos están ordenados calcular el valor mediano e indicad si 
la media coincide con la mediana.
*/
/***************************************************************************/

#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// Funcion EsEntero
/*
	Comprueba si un dato representa un numero entero.
	Pasa el terminador FIN como correcto.
	Devuelve true si es correcta y false en caso contrario.
*/

bool EsEnteroOFin (string dato){
	
	bool correcto = true;
	int inicio = 0;
	
	if (dato == "FIN") 
		correcto = true;
		
	else {
		if (dato.length() == 0)
			correcto = false;
		
		else {
			if (dato.at(0) == '-' || dato.at(0) == '+') {
                inicio = 1;
            }

            if (inicio == dato.length()) {
                correcto = false;
            }

            for (int i = inicio; i < dato.length(); i++) {
                if (!isdigit(dato.at(i))) {
                    correcto = false;
                }
            }
		}
	}	
	return correcto;
}

// Funcion Media
/*
	Calcula y devuelve la media de los datos del array
*/

double Media(int datos[], int cantidad) {
	
	int suma = 0;
	double media;
	
	for (int i=0; i < cantidad; i++){
		suma += datos[i];
	}
	
	media = suma / cantidad;
	
	return media;
}

// Funcion Mediana
/*
	Funcion para calcular la mediana de un array ordenado.
	Comprueba si el numero de datos usados es par o impar.
	Calcula y devuelve la mediana.
*/

double Mediana(int datos[], int cantidad) {

    double mediana;

    if (cantidad % 2 != 0) {
        mediana = datos[cantidad / 2];
    }
    else {
        mediana = (datos[cantidad / 2 - 1] +
                   datos[cantidad / 2]) / 2.0;
    }

    return mediana;
}

int main(){
	
	// Declaracion de variables y constantes

	const int TOPE = 30;
	
	int datos[TOPE];
	
	int utilizados_datos = 0;
	int un_dato;
	string dato;
	
	double media;
	double mediana;
	
	bool fin= false;
	bool dato_correcto;
	
	bool esta_ordenado;
	bool creciente = true;
	bool decreciente = true;
	
	bool iguales;
	
	// Entrada de datos
	
	while (utilizados_datos < TOPE && !fin) {

        dato_correcto = false;

        while (!dato_correcto) {

            cout << "Introduce un entero positivo (FIN para terminar): ";
            cin >> dato;

            if (dato == "FIN") {
                fin = true;
                dato_correcto = true;
            }
            else if (EsEnteroOFin(dato)) {

                un_dato = stoi(dato);

                if (un_dato > 0) {
                    datos[utilizados_datos] = un_dato;
                    utilizados_datos++;

                    dato_correcto = true;
                }
                else {
                    cout << "Error. El numero debe ser positivo." << endl;
                }
            }
            else {
                cout << "Error. El dato introducido no es un entero." << endl;
            }
        }
    }
	
	// Calculos
	
	// Calculo de la media
	
	media = Media(datos, utilizados_datos);
	
	// Comprobamos si está ordenado
	
	for (int i=0; i < utilizados_datos; i++){
		
		if (datos[i] < datos[i-1]) {
			creciente = false;
		}
			
		if (datos[i] > datos[i-1]) {
			decreciente = false;
		}
	}	
	
	esta_ordenado = creciente || decreciente;
	
	// Calculo de la mediana
	
	if (esta_ordenado){
		mediana = Mediana(datos, utilizados_datos);
	}
	
	// Comparamos la mediana con la media
	
	iguales = (media == mediana);
	
	// Salidas
	
	cout << "La media es: " << media << endl;
	
	if (esta_ordenado) {
		cout << "Los datos estan ordenados" << endl;
		
		if (decreciente) {
			cout << "Los elementos están ordenados de mayor a menor" << endl;
		}
		
		else {
			cout << "Los elementos están ordenados de menor a mayor" << endl;
		}
		
		cout << "La mediana es: " << mediana << endl;
		
		if (iguales) {
			cout << "La media coincide con la mediana." << endl;
		}
		
		else {
			cout << "La media no coincide con la mediana." << endl;
		}
	}
	
	else {
		cout << "Los datos no estan ordenados" << endl;
	}
	
	return 0;
}
