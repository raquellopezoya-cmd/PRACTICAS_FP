/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN XIV
//
/*
Defina un método BuscaHueco para intentar colocar a un grupo de personas de
forma contigua en una misma fila.
El método debe recibir el número de asientos a ocupar (num_plazas) y devolver 
el asiento (su fila y columna) a partir de la cual se puede situar el grupo. 
La columna será el primer asiento libre empezando por la izquierda (índice 
más bajo) y el resto de asientos asignados estarán a su derecha (índices más 
altos). Si no hubiera ninguna fila con num_plazas libres, el método devolverá 
-1 como valor de fila y columna.
Restricciones para la solución:
	a) Puede utilizar los campos de la clase que aparecen en la figura 83 pero 
	   no puede añadir nuevos, ni quitar ó modificar los indicados,
	b) No puede usar la clase string,
	c) Tampoco puede usar vectores/secuencias auxiliares.
	d) Se valorará la eficiencia y modularidad.
*/
/***************************************************************************/

#include <iostream>
using namespace std;

// Clase SalaCine

class SalaCine {
private:
    static const int NUM_FIL = 10;
    static const int NUM_COL = 10;
    bool ocupados[NUM_FIL][NUM_COL];

public:
    SalaCine() {
        for (int f = 0; f < NUM_FIL; f++) {
            for (int c = 0; c < NUM_COL; c++) {
                ocupados[f][c] = false;
            }
        }
    }
    
    void OcupaAsiento(int fila, int col) {
        if (fila >= 1 && fila <= NUM_FIL && col >= 1 && col <= NUM_COL) {
            ocupados[fila - 1][col - 1] = true;
        }
    }

    // Busca la primera fila y columna con num_plazas asientos libres contiguos.

    void BuscaHueco(int num_plazas, int &fila_encontrada, 
	                int &col_encontrada) const {
    	
        fila_encontrada = -1;
        col_encontrada = -1;

        if (num_plazas > 0 && num_plazas <= NUM_COL) {
        	
            bool encontrado = false;
            for (int f = 1; f <= NUM_FIL && !encontrado; f++) {
            	
                int col_aux = -1;
                if (BuscarEnFila(f, num_plazas, col_aux)) {
                    fila_encontrada = f;
                    col_encontrada = col_aux;
                    encontrado = true;
                }
            }
        }
    }
    
private:
	
	// Busca en una fila dada num_plazas libres contiguos, y si los encuentra,
    // guarda en col_encontrada la columna inicial

    bool BuscarEnFila(int fila, int num_plazas, int &col_encontrada) const {
    	
        int contador = 0;
        bool encontrado = false;
        int f_mat = fila - 1;

        for (int c = 1; c <= NUM_COL && !encontrado; c++) {
        	
            int c_mat = c - 1;

            if (!ocupados[f_mat][c_mat]) {
                contador++;
                
                if (contador == num_plazas) {
                    col_encontrada = c - num_plazas + 1;
                    encontrado = true;
                }
            }
            else {
                contador = 0;
            }
        }

        return encontrado;
    }
};

// Programa Principal 

int main() {
	
    SalaCine sala;

    sala.OcupaAsiento(1, 1);
    sala.OcupaAsiento(1, 2);
    sala.OcupaAsiento(1, 5);

    int fila = 0;
    int col = 0;

    sala.BuscaHueco(2, fila, col);
    cout << "Hueco para 2 plazas -> Fila: " << fila << ", Columna: " << col << endl;

    sala.BuscaHueco(4, fila, col);
    cout << "Hueco para 4 plazas -> Fila: " << fila << ", Columna: " << col << endl;

    sala.BuscaHueco(25, fila, col);
    cout << "Hueco para 25 plazas -> Fila: " << fila << ", Columna: " << col << endl;

    return 0;
}
