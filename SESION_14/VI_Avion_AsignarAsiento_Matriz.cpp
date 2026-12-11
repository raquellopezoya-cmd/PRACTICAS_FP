/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN XIV
//
/*
En este ejercicio se va a profundizar en este problema y se va a trabajar con 
la clase Avion que va a contener una matriz de datos bool para poder gestionar 
las asignaciones de asientos. De manera adicional proponemos incorporar clases 
lectoras para la lectura de los números de fila (LectorEnteros) y asiento 
(LectorCaracteres) considerando que su implementación requeriría, también, 
para que el dieño de la solución fuera correcta, la presencia de la clase 
ManipuladorString.
*/
/***************************************************************************/

#include <iostream>
#include <string>
using namespace std;

// Clase Avion

class Avion {
private:
    static const int MAX_FILAS = 20;
    static const int MAX_ASIENTOS_FILA = 6;
    static const int MAX_NUM_PLAZAS = MAX_FILAS * MAX_ASIENTOS_FILA;
    bool ocupacion[MAX_FILAS][MAX_ASIENTOS_FILA];

    int num_filas;
    int num_asientos_fila;
    int num_max_plazas_ocupadas;
    int num_plazas_ocupadas;

    static const int MIN_FILA_DEF = 1;
    static const char MIN_ASIENTO_DEF = 'A';
    static const char MAX_ASIENTO_DEF = 'Z';
    int min_fila;
    int max_fila;
    char min_asiento;
    char max_asiento;

    void InicializarMatrizLibre() {
        for (int f = 0; f < MAX_FILAS; f++) {
            for (int c = 0; c < MAX_ASIENTOS_FILA; c++) {
                ocupacion[f][c] = false;
            }
        }
        num_plazas_ocupadas = 0;
    }

    int IndiceFila(int la_fila) const {
        return la_fila - min_fila;
    }

    int IndiceAsiento(char el_asiento) const {
        return el_asiento - min_asiento;
    }

public:
    Avion() {
        num_filas = MAX_FILAS;
        num_asientos_fila = MAX_ASIENTOS_FILA;
        num_max_plazas_ocupadas = num_filas * num_asientos_fila;
        min_fila = MIN_FILA_DEF;
        max_fila = min_fila + num_filas - 1;
        min_asiento = MIN_ASIENTO_DEF;
        max_asiento = min_asiento + num_asientos_fila - 1;
        InicializarMatrizLibre();
    }

    Avion(int el_num_filas, int el_num_asientos_fila,
          int el_min_fila, char el_min_asiento) {
        if (el_num_filas >= 0 && el_num_filas <= MAX_FILAS) {
            num_filas = el_num_filas;
        }
        else {
            num_filas = 0;
        }

        if (el_num_asientos_fila >= 0 && 
		    el_num_asientos_fila <= MAX_ASIENTOS_FILA) {
		    	
            num_asientos_fila = el_num_asientos_fila;
        }
        else {
            num_asientos_fila = 0;
        }

        num_max_plazas_ocupadas = num_filas * num_asientos_fila;

        if (el_min_fila >= MIN_FILA_DEF) {
            min_fila = el_min_fila;
        }
        else {
            min_fila = MIN_FILA_DEF;
        }

        if (num_filas > 0) {
            max_fila = min_fila + num_filas - 1;
        }
        else {
            max_fila = min_fila - 1;
        }

        if (el_min_asiento >= MIN_ASIENTO_DEF 
		    && el_min_asiento <= MAX_ASIENTO_DEF) {
		    	
            min_asiento = el_min_asiento;
        }
        else {
            min_asiento = MIN_ASIENTO_DEF;
        }

        if (num_asientos_fila > 0) {
            char candidato_max = min_asiento + num_asientos_fila - 1;
            if (candidato_max <= MAX_ASIENTO_DEF) {
                max_asiento = candidato_max;
            }
            else {
                max_asiento = MAX_ASIENTO_DEF;
                num_asientos_fila = max_asiento - min_asiento + 1;
                num_max_plazas_ocupadas = num_filas * num_asientos_fila;
            }
        }
        else {
            max_asiento = min_asiento - 1;
        }
        InicializarMatrizLibre();
    }

    int GetMinFila() const {
        return min_fila;
    }

    int GetMaxFila() const {
        return max_fila;
    }

    char GetMinAsiento() const {
        return min_asiento;
    }

    char GetMaxAsiento() const {
        return max_asiento;
    }

    bool AvionLleno() const {
        return num_plazas_ocupadas >= num_max_plazas_ocupadas;
    }

    bool EstaOcupadoAsiento(int la_fila, char el_asiento) const {
        int f = IndiceFila(la_fila);
        int c = IndiceAsiento(el_asiento);
        return ocupacion[f][c];
    }

    void MarcaOcupado(int la_fila, char el_asiento) {
        int f = IndiceFila(la_fila);
        int c = IndiceAsiento(el_asiento);
        if (!ocupacion[f][c]) {
            ocupacion[f][c] = true;
            num_plazas_ocupadas++;
        }
    }

    void MarcaLibre(int la_fila, char el_asiento) {
        int f = IndiceFila(la_fila);
        int c = IndiceAsiento(el_asiento);
        if (ocupacion[f][c]) {
            ocupacion[f][c] = false;
            num_plazas_ocupadas--;
        }
    }

    string ToString() const {
        string cad = "";
        cad = cad + "Filas: " + to_string(num_filas) +
              " (" + to_string(min_fila) + ".." + to_string(max_fila) + ")\n";
        cad = cad + "Asientos/fila: " + to_string(num_asientos_fila) +
              " (" + min_asiento + ".." + max_asiento + ")\n";
        cad = cad + "Ocupadas: " + to_string(num_plazas_ocupadas) +
              "/" + to_string(num_max_plazas_ocupadas) + "\n";

        for (int f = 0; f < num_filas; f++) {
            cad = cad + "Fila " + to_string(min_fila + f) + ": ";
            for (int c = 0; c < num_asientos_fila; c++) {
                char letra = min_asiento + c;
                cad = cad + letra;
                if (ocupacion[f][c]) {
                    cad = cad + "[X] ";
                }
                else {
                    cad = cad + "[ ] ";
                }
            }
            cad = cad + "\n";
        }
        return cad;
    }
};

// Programa Principal

int main() {
	
    Avion avion(4, 3, 10, 'A');
    avion.MarcaOcupado(10, 'A');
    avion.MarcaOcupado(12, 'C');

    cout << avion.ToString();
    cout << "Esta ocupado 10A? " << avion.EstaOcupadoAsiento(10, 'A') << endl;
    cout << "Avion lleno? " << avion.AvionLleno() << endl;

    avion.MarcaLibre(10, 'A');
    cout << "\nTras liberar 10A:\n" << avion.ToString();

    return 0;
}
