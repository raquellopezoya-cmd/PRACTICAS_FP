/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN X
//
/*
Queremos ampliar la funcionalidad del programa para que sea capaz de calcular 
la asignación de escaños para más de una provincia y proporcione el resultado 
global. El programa mostrará cuántos escaños obtuvo cada partido, ordenados 
decrecientemente por escaños. En caso de empate, el que obtuvo mayor número 
de votos tiene prioridad.
*/
/***************************************************************************/

#include <iostream>
#include <string>
using namespace std;

// Tipo de dato InfoProvincia

struct InfoProvincia {
	string nombre_provincia; // Nombre de la provincia
	int escagnos_provincia;  // Escaños a repartir
};

// Tipo de dato InfoPartido

struct InfoPartido {
	string nombre_partido; // Nombre del partido
	int escagnos;          // Escagnos
	int votos;             // Votos
};


int main() {

	// Declaracion de variables y constantes
	
	const int CAPACIDAD_PROVINCIAS = 50;
	InfoProvincia provincias[CAPACIDAD_PROVINCIAS];
	int num_provincias = 0;
	
	const int CAPACIDAD_PARTIDOS = 20;
	InfoPartido partidos[CAPACIDAD_PARTIDOS];
	int num_partidos = 0;
	
	int votos [CAPACIDAD_PROVINCIAS][CAPACIDAD_PARTIDOS] = {0};
	
	int num_total_escagnos;
	
	int partido_ganador;
    double cociente;
    double cociente_maximo;

    int posicion_mayor;
    InfoPartido auxiliar;
	
	// Entrada de datos

	cin >> num_total_escagnos;
	
	cin >> num_provincias;

	cin >> num_partidos;
	
	// Leemos las provincias
	
	for (int i=0; i < num_provincias; i++) {
		
		cin >> provincias[i].nombre_provincia;
		cin >> provincias[i].escagnos_provincia;
	}
	
	// Leemos los partidos
	
	for (int i=0; i < num_partidos; i++) {
		
		cin >> partidos[i].nombre_partido;

	    partidos[i].escagnos = 0;
	    partidos[i].votos = 0;
	}
	
	// Reyenamos la matriz de votos

    for (int i = 0; i < num_provincias; i++) {
        for (int j = 0; j < num_partidos; j++) {
        	
            cin >> votos[i][j];
            partidos[j].votos += votos[i][j];
        }
    }
	
	// Calculos
	
	// Repartimos los escagnos de cada provincia
	
    for (int i = 0; i < num_provincias; i++) {

        // Inicializamos los escagnos de cada provincia a cero

        for (int j = 0; j < num_partidos; j++) {
            partidos[j].escagnos = 0;
        }

        // Repartimos los escagnos de la provincia actual

        for (int j = 0; j < provincias[i].escagnos_provincia; j++) {

            cociente_maximo = 0;
            partido_ganador = 0;

            for (int k = 0; k < num_partidos; k++) {

                cociente = (double) votos[i][k] / (partidos[k].escagnos + 1);

                if (cociente > cociente_maximo) {
                    cociente_maximo = cociente;
                    partido_ganador = k;
                }
            }

            // El partido ganador obtiene un escagno
            
            partidos[partido_ganador].escagnos++;

        }
    }
	
	// Ahora ordenamos los partidos de mayor a menor numero de escaños
	
    for (int i = 0; i < num_partidos - 1; i++) {

        posicion_mayor = i;

        for (int j = i + 1; j < num_partidos; j++) {

            if (partidos[j].escagnos > partidos[posicion_mayor].escagnos) {
                posicion_mayor = j;
            }
            else if (partidos[j].escagnos == partidos[posicion_mayor].escagnos) {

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
	
        cout << "Partido " << i
             << ": nombre = " << partidos[i].nombre_partido
             << ", votos = " << partidos[i].votos
             << ", escagnos = " << partidos[i].escagnos << endl;
	}

	return 0;
}
