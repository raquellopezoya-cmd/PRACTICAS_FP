/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN XI
//
/*
Definid ahora una clase para representar
una progresión geométrica.
a) Diseñad la clase pensando cuáles serían los datos miembro esenciales que 
definen una progresión geométrica, así como el constructor de la clase.
b) Definid el método Termino que devuelva el término k-ésimo,
c) Definid los métodos SumaHastaInfinito, SumaHasta y MultiplicaHasta.
d) Cread un programa principal que llame a los anteriores métodos.
Finalidad: Comparar la ventaja de un diseño con clases frente a otro realizado 
con funciones. Dificultad Baja.
*/
/***************************************************************************/

#include <iostream>
#include <cmath>
using namespace std;

// Definimos la clase

class ProgresionGeometrica {
private:
	double a1;
	double r;
	int k;
	
public:
	
	// Constructor
	
	ProgresionGeometrica(double primer_termino, double razon, int n_terminos) {
		a1 = primer_termino;
		r = razon;
		k = n_terminos;
	}
	
	// Metodos de acceso
	
	double GetA1() {
		return a1;
	}
	
	double GetR() {
		return r;
	}
	
	int GetK() {
		return k;
	}
	
	// Metodo Termino
	
	double Termino (int k) {
		
		return a1 * pow(r, k-1);
	}
	
	// Metodo SumaHasta
	// Calcula la suma de los primeros k terminos
	
	double SumaHasta() {
		
		double suma;

	    if (r == 1) {
	        suma = a1 * k;
	    }
	    else {
	        suma = a1 * (pow(r, k) - 1) / (r - 1);
	    }
	
	    return suma;
	}
	
	// Metodo SumaHastaInfinito
	// Calcula la suma de la progresion hasta infinito

	double SumaHastaInfinito() {
		
	    double suma = a1 / (1 - r);
	
	    return suma;
	}
	
	// Metodo MultiplicaHasta
	// Calcula el producto de los primeros k terminos
	
	double MultiplicaHasta() {
		
	    double ultimo = Termino(k);
	    double producto;
	
	    producto = sqrt(pow(a1 * ultimo, k));
	
	    return producto;
	}
};

int main() {
	
    double a1, r;
    int k;

    cout << "Introduce el primer termino: ";
    cin >> a1;

    cout << "Introduce la razon: ";
    cin >> r;

    cout << "Introduce el numero de terminos: ";
    cin >> k;
    
    // Creamos el objeto de la clase
    
    ProgresionGeometrica progresion(a1, r, k);
    
    // Calculamos el termino k-esimo
    
    cout << "Termino " << k << ": " << progresion.Termino(k) << endl;

    // Calculamos la suma de los primeros k terminos
    
    cout << "Suma de los primeros " << k << " terminos: "
         << progresion.SumaHasta() << endl;

    // Calculamos la suma hasta infinito si es posible
    
    if (r > -1 && r < 1) {
        cout << "Suma hasta infinito: "
             << progresion.SumaHastaInfinito() << endl;
    }
    else {
        cout << "No se puede calcular la suma hasta infinito."
             << endl;
    }

    // Calculamos el producto de los primeros k terminos
    
    cout << "Producto de los primeros " << k << " terminos: "
         << progresion.MultiplicaHasta() << endl;

    return 0;
}
