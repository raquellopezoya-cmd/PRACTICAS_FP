/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN XIV
//
/*
Implemente el método público Ascender que, dada una coordenada de inicio, 
busque un camino para llegar a la máxima altura que sea posible. Devolverá 
un objeto SecuenciaCoordenadas con las coordenadas del camino. 
*/
/***************************************************************************/

#include <iostream>
using namespace std;

// Clase Coordenada

class Coordenada {
private:
    int fila;
    int columna;

public:
    Coordenada() {
        fila = 0;
        columna = 0;
    }

    void SetFila(int fil) {
        fila = fil;
    }

    void SetColumna(int col) {
        columna = col;
    }

    void SetCoordenadas(int fil, int col) {
        fila = fil;
        columna = col;
    }

    int GetFila() const {
        return fila;
    }

    int GetColumna() const {
        return columna;
    }
};

// Clase SecuenciaCoordenadas

class SecuenciaCoordenadas {
private:
    static const int MAX_COORDINADAS = 100;
    Coordenada v[MAX_COORDINADAS];
    int num_coordenadas;

public:
    SecuenciaCoordenadas() {
        num_coordenadas = 0;
    }

    void Aniade(Coordenada posicion) {
        if (num_coordenadas < MAX_COORDINADAS) {
            v[num_coordenadas] = posicion;
            num_coordenadas++;
        }
    }

    Coordenada Elemento(int i) const {
        return v[i];
    }

    int Capacidad() const {
        return MAX_COORDINADAS;
    }

    int TotalUtilizados() const {
        return num_coordenadas;
    }
};

// Clase Mapa

class Mapa {
private:
    static const int NUM_FILAS = 50;
    static const int NUM_COLUMNAS = 100;
    int matriz_privada[NUM_FILAS][NUM_COLUMNAS];
    int filas_utilizadas;
    int columnas_utilizadas;

    bool EsPosicionValida(int fil, int col) const {
        return (fil >= 0 && fil < filas_utilizadas &&
                col >= 0 && col < columnas_utilizadas);
    }

    // Busca la primera cuya altura sea 1 unidad mayor que la de actual
    
    bool BuscarSiguientePaso(Coordenada actual, Coordenada &siguiente) const {
    	
        int f_act = actual.GetFila();
        int c_act = actual.GetColumna();
        int altura_objetivo = matriz_privada[f_act][c_act] + 1;
        bool encontrada = false;

        for (int df = -1; df <= 1 && !encontrada; df++) {
            for (int dc = -1; dc <= 1 && !encontrada; dc++) {
            	
                int nf = f_act + df;
                int nc = c_act + dc;

                if (EsPosicionValida(nf, nc) && 
				    matriz_privada[nf][nc] == altura_objetivo) {
				    	
                    siguiente.SetCoordenadas(nf, nc);
                    encontrada = true;
                }
            }
        }
        return encontrada;
    }

public:
    Mapa() {
        filas_utilizadas = 0;
        columnas_utilizadas = 0;
    }

    int NumeroFilas() const {
        return filas_utilizadas;
    }

    int NumeroColumnas() const {
        return columnas_utilizadas;
    }

    int Altura(int fila, int col) const {
        return matriz_privada[fila][col];
    }

    // Método para cargar datos de prueba en el mapa
    
    void Inicializa(int filas, int columnas, int datos[][NUM_COLUMNAS]) {
    	
        if (filas > 0 && filas <= NUM_FILAS && columnas > 0 
		    && columnas <= NUM_COLUMNAS) {
		    	
            filas_utilizadas = filas;
            columnas_utilizadas = columnas;
            
            for (int i = 0; i < filas_utilizadas; i++) {
                for (int j = 0; j < columnas_utilizadas; j++) {
                    matriz_privada[i][j] = datos[i][j];
                }
            }
        }
    }

    // Devuelve la secuencia de coordenadas del camino de ascensión desde inicio
    
    SecuenciaCoordenadas Ascender(Coordenada inicio) const {
        SecuenciaCoordenadas camino;

        if (!EsPosicionValida(inicio.GetFila(), inicio.GetColumna())) {
            return camino;
        }

        Coordenada actual = inicio;
        camino.Aniade(actual);

        bool puede_subir = true;

        while (puede_subir &&
               matriz_privada[actual.GetFila()][actual.GetColumna()] < 9 &&
               camino.TotalUtilizados() < camino.Capacidad()) {

            Coordenada siguiente;
            
            if (BuscarSiguientePaso(actual, siguiente)) {
                camino.Aniade(siguiente);
                actual = siguiente;
            }
            else {
                puede_subir = false;
            }
        }
        return camino;
    }
};

// Programa Principal

int main() {
	
	//Declaración de variables
	 
    Mapa mapa;
    
    int datos[5][100] = {
        {0, 1, 2, 1, 0},
        {2, 2, 3, 2, 1},
        {3, 4, 5, 4, 2},
        {5, 6, 7, 8, 9},
        {4, 5, 6, 7, 8}
    };

    mapa.Inicializa(5, 5, datos);

    Coordenada inicio;
    inicio.SetCoordenadas(0, 0);

    SecuenciaCoordenadas ruta = mapa.Ascender(inicio);
    
    // Salidas

    cout << "Camino de ascension (" << ruta.TotalUtilizados() 
	     << " pasos):" << endl;
    
    for (int i = 0; i < ruta.TotalUtilizados(); i++) {
        Coordenada c = ruta.Elemento(i);
        cout << "(" << c.GetFila() << ", " << c.GetColumna()
             << ") -> altura " << mapa.Altura(c.GetFila(), c.GetColumna()) 
			 << endl;
    }
    
    return 0;
}
