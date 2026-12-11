/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN IX
//
/*
Escribir un programa que lea un número indeterminado de números positivos 
(termina la lectura cuando se introduce un negativo) aunque nunca leerá más 
de 50. Conforme los va leyendo, los va almacenando en un vector, datos.
A continuación elimina del vector los valores repetidos, dejando una sola copia. 
No se dejan huecos en el vector y todos los números quedan agrupados en las 
posiciones más bajas del vector.
Implementar tres versiones del borrado:
	c) Implementar el algoritmo que usa dos apuntadores, posicion_lectura y
	posicion_escritura, que nos van indicando, en cada momento, la componente 
	que se está leyendo y el sitio dónde tiene que escribirse.
*/
/***************************************************************************/

#include <iostream> 
#include <string>
using namespace std;

int main() {
	
	// Declaracion de variables y constantes
	
	const int MAX_DATOS = 50;
	int datos[MAX_DATOS];
	
	int total_utilizados = 0;
	int dato;
	
	bool sigo = true;
	bool repetido = false;
	
	int pos_lectura = 0;   // Posicion del numero que estamos analizando
	int pos_escritura = 0; // Marca cuantos numeros distintos llevamos
	
	// Entrada de datos
	
	cin >> dato;
	
	while (dato >= 0 && sigo) {
	
		datos[total_utilizados] = dato;
		total_utilizados++;
		
		if (total_utilizados == MAX_DATOS)
			sigo = false;
			
		else 
			cin >> dato;
	}
	
	// Mostramos los datos originales
	
	cout << "Datos originales: "; 
	
	for (int i=0; i < total_utilizados; i++) {
		
		cout << datos [i] << " ";
	}
	
	// Calculos
	
	// Recorremos el vector buscando numeros repetidos
	
	for (pos_lectura=0; pos_lectura < total_utilizados; pos_lectura++) {
		
		repetido = false;
		
		for (int i=0; i < pos_escritura; i++) {
		
			if (datos[pos_lectura] == datos[i]) {
			
				repetido = true;
			}
		}
		
		if (repetido == false) {
			
			datos[pos_escritura] = datos[pos_lectura];
			pos_escritura++;
		}
	}	
	
	total_utilizados = pos_escritura;
	
	// Salidas
	
	cout << "Datos tras eliminar los repetidos: ";
	
		for (int i=0; i < total_utilizados; i++) {
		
			cout << datos [i] << " ";
		}
	
	return 0;
}
