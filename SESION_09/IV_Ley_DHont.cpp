/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN IX
//
/*
Se quiere construir un programa que lea el número total de escaños a distribuir, 
el número de partidos que han participado en las elecciones y el nombre y los 
votos obtenidos por cada uno de ellos. El programa mostrará cuántos escaños 
obtuvo cada partido, ordenados decrecientemente por escaños. En caso de empate, 
el que obtuvo mayor número de votos se muestra antes.

La asignación de los escaños se hace a través de un proceso iterativo en el que 
en cada iteración se asigna un escaño a un partido y así hasta llegar al número 
total de escaños a repartir. Se calculan cocientes sucesivos para cada partido 
político. La fórmula de los cocientes es: cociente = IVi/(Si + 1) donde IVi es 
el número total de votos obtenidos por el partido i y Si es el número de escaños 
que ha obtenido hasta el momento el partido i.

El número de votos recibidos por cada partido se divide sucesivamente por cada 
uno de los divisores, desde 1 hasta el número total de escaños a repartir. La 
asignación de cada escaño se determina hallando el máximo de los cocientes y 
asignando a cada uno un escaño, hasta que estos se agoten.
*/
/***************************************************************************/

#include <iostream>
#include <string>
using namespace std;

// Tipo de dato Partido

struct Partido {
	string nombre; // Nombre del partido
	long votos;    // Votos recibidos
	int escagnos;  // Escaños conseguidos
};

int main() {

	// Declaracion de variables y constantes
	
	const int MAX_PARTIDOS = 50;
	
	Partido partidos[MAX_PARTIDOS];
	
	int total_escagnos;
	int num_partidos;
	
	int partido_ganador;
	double cociente;
	double cociente_maximo;
	
	int posicion_mayor;
	Partido auxiliar;
	
	// Entrada de datos

	cin >> total_escagnos;

	cin >> num_partidos;
	
	for (int i=0; i < num_partidos; i++) {
		
		cin >> partidos[i].nombre;
		cin >> partidos[i].votos;
		
		partidos[i].escagnos = 0; // Inicializamos a 0 los escagnos del partido
	}
	
	// Calculos
	
	// Repartimos los escagnos
	
	for (int i=0; i < total_escagnos; i++) {
		
		cociente_maximo = 0;
		partido_ganador = 0;
	
		for (int j=0; j < num_partidos; j++) {
		
			cociente = (double) partidos[j].votos / (partidos[j].escagnos + 1);
			
			if (cociente > cociente_maximo) {
			
				cociente_maximo = cociente;
				
				partido_ganador = j;
			}
		}
		
		partidos[partido_ganador].escagnos++;
	}
	
	// Ahora ordenamos los partidos de mayor a menor numero de escaños
	
	for (int i=0; i < num_partidos; i++) {
	
		posicion_mayor = i;
		
		for (int j=i+1; j < num_partidos; j++) {
		
			if (partidos[j].escagnos > partidos[posicion_mayor].escagnos) {
			
				posicion_mayor = j;
			}
			
			else if (partidos[j].escagnos == partidos[posicion_mayor].escagnos){
			
				if (partidos[j].votos > partidos[posicion_mayor].votos) {
				
					posicion_mayor = j;
				}
			}
		}
		
		auxiliar = partidos[i];
		partidos[i] = partidos[posicion_mayor];
		partidos[posicion_mayor] = auxiliar;
	}	
	
	// Salidas

	for (int i=0; i < num_partidos; i++) {
	
		cout << "Partido " << i << ": nombre = " << partidos[i].nombre 
			 << ", votos = " << partidos[i].votos
			 << ", escaños = " << partidos[i].escagnos << endl;
	}

	return 0;
}
