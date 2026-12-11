/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN XI
//
/*
Definid una clase llamada Fibonacci. Para almacenar los elementos de la serie 
se usará un vector de TAMANIO enteros. Al constructor se le pasará como 
parámetro el valor de n. Escribid, al menos, los siguientes métodos:
• GetOrden() para obtener el valor de n.
• void CalculaPrimeros(int k) para que calcule los k primeros elementos.
• int TotalCalculados() que devuelva cuántos elementos hay almacenados.
• int Elemento(int i) para que devuelva el elemento i-ésimo.
*/
/***************************************************************************/

#include <iostream>
#include <iomanip>
using namespace std;

// Clase Fibonacci

class Fibonacci {
private:
    static const int TAMANIO = 100;
    int orden;
    int valores[TAMANIO];
    int num_calculados;
    int num_pedidos;

public:
	
	// Constructor
	
    Fibonacci(int n) {
        orden = n;
        num_calculados = 0;
        num_pedidos = 0;
    }
    
    // Metodos de acceso

    int GetOrden() {
        return orden;
    }

    int GetNumValoresPedidos() {
        return num_pedidos;
    }

    int TotalCalculados() {
        return num_calculados;
    }

    int Elemento(int i) {
        return valores[i];
    }
    
    // Metodo CalculaPrimeros
    // Calcula los primeros elementos de la sucesion

    void CalculaPrimeros(int k) {
        num_pedidos = k;
        num_calculados = 0;

        int suma;

        for (int i = 0; i < k && num_calculados < TAMANIO; i++) {

            if (i < 2) {
                valores[i] = 1;
            }
            else {
                suma = 0;

                int inicio = i - orden;

                if (inicio < 0) {
                    inicio = 0;
                }

                for (int j = inicio; j < i; j++) {
                    suma = suma + valores[j];
                }

                valores[i] = suma;
            }

            num_calculados++;
        }
    }
};

// Programa principal

int main() {
	
	// Declaracion de variables
	
	int n, k;
	
	// Entrada de datos

    cout << "Introduce el orden de la sucesion: ";
    cin >> n;

    cout << "Introduce el numero de terminos que quieres calcular: ";
    cin >> k;
    
    // Calculos

    Fibonacci fib(n);

    fib.CalculaPrimeros(k);
    
    // Salidas

    cout << endl;
    cout << "Creada sucesion de Fibonacci de orden "
         << fib.GetOrden() << endl;

    cout << "Pedidos los primeros "
         << fib.GetNumValoresPedidos() << " valores." << endl;

    cout << "Obtenidos los primeros "
         << fib.TotalCalculados() << " valores." << endl;

    cout << endl;
    cout << "Valores calculados: " << endl;

    for (int i = 0; i < fib.TotalCalculados(); i++) {
        cout << setw(5) << fib.Elemento(i);
    }

    cout << endl;

    return 0;
}
