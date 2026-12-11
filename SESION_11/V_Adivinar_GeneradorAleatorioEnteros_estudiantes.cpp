/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN XI
//
/*
En este caso, el número aleatorio que genera el programa para ser adivinado se 
calcula con la clase GeneradorAleatorioEnteros. 
Cada vez que se llame al método Siguiente, éste devolverá un valor aleatorio en 
el rango especificado.
Finalidad: Enfatizar la importancia de la ocultación de información y de la 
interfaz pública de una clase. Dificultad Baja.
*/
/***************************************************************************/

#include <iostream>
#include <random>  // para la generación de números pseudoaleatorios
#include <chrono>  // para la semilla
using namespace std;

/////////////////////////////////////////////////////////////////////////////
class GeneradorAleatorioEnterosBasico
{  
private:
	
	mt19937 generador_mersenne;    // Mersenne twister
	uniform_int_distribution<int>  distribucion_uniforme;

public:
	
	/************************************************************************/
	// Método de inicialización para generar valores aleatorios [0,1]
	
	void Inicializa (void) {	
		Inicializa (0, 1);
	}
	
	/************************************************************************/
	// Método de inicialización para generar valores aleatorios [min,max]

	void Inicializa (int min, int max) {
		
		const int A_DESCARTAR = 70000;
		// ACM TOMS Volume 32 Issue 1, March 2006
		
		auto semilla = Nanosec();
		generador_mersenne.seed(semilla);
		generador_mersenne.discard(A_DESCARTAR);
		distribucion_uniforme = uniform_int_distribution<int> (min, max);
	}
	
	/************************************************************************/
	// Devuelve un número aleatorio de acuerdo a los valores indicados en 
	// la inicialización. 
	
	int Siguiente(void) {
	  return (distribucion_uniforme(generador_mersenne));
	}
	
	/************************************************************************/
	
private: 

	/************************************************************************/
	// Brevemente: obtiene el número de nanosegundos que ha transcurrido 
	// desde la "Unix epoch" (01/01/1970). Un buen valor para ser "semilla" 
	// de un generador de números aleatorios. 
	
	long long Nanosec(){
		
		return (chrono::high_resolution_clock::
				now().time_since_epoch().count());
	}
	
	/************************************************************************/
};

/////////////////////////////////////////////////////////////////////////////

int main() {
	
	// Declaracion de constantes y variables
	
	const int MIN = 1;
	const int MAX = 100;
	const int TERMINADOR = -1;
	
	
	GeneradorAleatorioEnterosBasico generador; // Creamos un objeto de la clase
	int incognita;
	
	generador.Inicializa(MIN, MAX);
	
	incognita = generador.Siguiente(); // Obtemenos un numero aleatorio
	
	// Entrada de datos
	
	int intento;
	
	cout << "Adivina el numero entre " << MIN << " y " << MAX << ": ";
	cin >> intento;
	
	while (intento != incognita && intento != TERMINADOR) {
		
		if (intento > incognita) {
			cout << "Te has pasado." << endl;
		}
		else {
			cout << "El numero buscado es mayor." << endl;
		}
		
		cout << "Introduce otro numero: ";
		cin >> intento;
	}
	
	if (intento == incognita) {
		cout << "Has acertado" << endl;
	}
	else {
		cout << "El juego ha terminado" << endl;
	}
	return 0;
}
