/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN XIII
//
/*
Ampliar la clase TablaRectangularEnteros con un método que busque la fila de
la matriz que más se parezca a un vector de enteros (clase SecuenciaEnteros) al
que llamaremos referencia. El método devolverá el número de la fila.
*/
/***************************************************************************/

#include <iostream>
using namespace std;

// Clase SecuenciaEnteros

class SecuenciaEnteros {
private:
    static const int MAX = 100;
    int v[MAX];
    int util;

public:
    SecuenciaEnteros() {
        util = 0;
    }

    int Capacidad() const {
        return MAX;
    }

    int NumEnteros() const {
        return util;
    }

    int MaximoEnteros() const {
        return MAX;
    }

    int Elemento(int indice) const {
        return v[indice];
    }

    void Aniade(int valor) {
        if (util < MAX) {
            v[util] = valor;
            util++;
        }
    }

    void Modifica(int indice, int valor) {
        if (indice >= 0 && indice < util) {
            v[indice] = valor;
        }
    }
};

// Clase TablaRectangularEnteros

class TablaRectangularEnteros {
private:
    static const int NUM_FILS = 50;
    static const int NUM_COLS = 50;
    int matriz_privada[NUM_FILS][NUM_COLS];
    int filas_utilizadas;
    int cols_utilizadas;

    // Calcula la distancia euclídea al cuadrado entre la fila y referencia
    
    int DistanciaCuadradoAFila(int fila, 
	                           const SecuenciaEnteros &referencia) const {
	                           	
        int suma_cuadrados = 0;
        int lim = referencia.NumEnteros();

        if (cols_utilizadas < lim) {
            lim = cols_utilizadas;
        }

        for (int j = 0; j < lim; j++) {
            int dif = matriz_privada[fila][j] - referencia.Elemento(j);
            suma_cuadrados = suma_cuadrados + dif * dif;
        }

        return suma_cuadrados;
    }

public:
    TablaRectangularEnteros() {
        filas_utilizadas = 0;
        cols_utilizadas = 0;
    }

    TablaRectangularEnteros(int num_columnas) {
        filas_utilizadas = 0;
        if (num_columnas > 0 && num_columnas <= NUM_COLS) {
            cols_utilizadas = num_columnas;
        }
        else {
            cols_utilizadas = 0;
        }
    }

    int CapacidadFilas() const {
        return NUM_FILS;
    }

    int CapacidadColumnas() const {
        return NUM_COLS;
    }

    int FilasUtilizadas() const {
        return filas_utilizadas;
    }

    int ColumnasUtilizadas() const {
        return cols_utilizadas;
    }

    int Elemento(int fila, int columna) const {
        return matriz_privada[fila][columna];
    }

    void Aniade(SecuenciaEnteros fila_nueva) {
        if (filas_utilizadas < NUM_FILS) {
            if (filas_utilizadas == 0 && cols_utilizadas == 0) {
                cols_utilizadas = fila_nueva.NumEnteros();
            }
            if (fila_nueva.NumEnteros() == cols_utilizadas) {
                for (int j = 0; j < cols_utilizadas; j++) {
                   matriz_privada[filas_utilizadas][j] = fila_nueva.Elemento(j);
                }
                filas_utilizadas++;
            }
        }
    }

    // Devuelve el índice de fila con menor distancia euclídea respecto a 
	// referencia
	
    int FilaMasParecida(SecuenciaEnteros referencia, 
	                    SecuenciaEnteros filas_a_comparar) const {
	                    	
        int mejor_fila = -1;
        int menor_dist_cuadrado = 0;
        bool hay_candidata = false;

        for (int k = 0; k < filas_a_comparar.NumEnteros(); k++) {
            int fila_idx = filas_a_comparar.Elemento(k);

            if (fila_idx >= 0 && fila_idx < filas_utilizadas) {
                int dist2 = DistanciaCuadradoAFila(fila_idx, referencia);

                if (!hay_candidata || dist2 < menor_dist_cuadrado) {
                    menor_dist_cuadrado = dist2;
                    mejor_fila = fila_idx;
                    hay_candidata = true;
                }
            }
        }

        return mejor_fila;
    }
};

SecuenciaEnteros CrearSecuencia(const int datos[], int n) {
    SecuenciaEnteros sec;
    for (int i = 0; i < n; i++) {
        sec.Aniade(datos[i]);
    }
    return sec;
}

// Funcion Principal 

int main() {
	
    TablaRectangularEnteros tabla(4);

    int f0[] = {3, 1, 0, 8};
    int f1[] = {4, 5, 1, 5};
    int f2[] = {5, 7, 1, 7};
    int f3[] = {7, 9, 6, 1};
    int f4[] = {4, 9, 5, 5};
    int f5[] = {2, 8, 2, 2};
    int f6[] = {7, 3, 2, 5};

    tabla.Aniade(CrearSecuencia(f0, 4));
    tabla.Aniade(CrearSecuencia(f1, 4));
    tabla.Aniade(CrearSecuencia(f2, 4));
    tabla.Aniade(CrearSecuencia(f3, 4));
    tabla.Aniade(CrearSecuencia(f4, 4));
    tabla.Aniade(CrearSecuencia(f5, 4));
    tabla.Aniade(CrearSecuencia(f6, 4));

    int ref_datos[] = {2, 8, 1, 1};
    int cmp_datos[] = {0, 2, 4, 5};

    SecuenciaEnteros referencia = CrearSecuencia(ref_datos, 4);
    SecuenciaEnteros filas_a_comparar = CrearSecuencia(cmp_datos, 4);

    int fila_ganadora = tabla.FilaMasParecida(referencia, filas_a_comparar);
    cout << "Fila mas parecida: " << fila_ganadora << endl;

    return 0;
}
