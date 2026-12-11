/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN XIV
//
/*
Mejore la solución del ejercicio 87 de esta misma relación de problemas 
incorporando una clase escritora asociada a la clase Avion. Como consecuencia 
deberá descartar el método ToString de la clase Avion.
Los parámetros útiles para la presentación de un dato Avion serán los datos 
(privados, por supuesto) de la clase EscritorAvion. Añadiremos una referencia 
al objeto Avion que deseamos monitorizar ya que de esta manera cualquier cambio 
en el objeto Avion se verá reflejado.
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

        if (el_num_asientos_fila >= 0 
		    && el_num_asientos_fila <= MAX_ASIENTOS_FILA) {
		    	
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

    int GetNumFilas() const {
        return num_filas;
    }

    int GetNumAsientosFila() const {
        return num_asientos_fila;
    }

    int GetNumPlazasOcupadas() const {
        return num_plazas_ocupadas;
    }

    int GetNumMaxPlazasOcupadas() const {
        return num_max_plazas_ocupadas;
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
};

// Clase EcritorAvion

class EscritorAvion {
private:
    static const char HUECO_DEF = '.';
    static const char OCUPADO_DEF = 'X';
    static const int ANCHO_DEF = 5;
    static const char RELLENO_DEF = ' ';

    Avion & a;
    char hueco;
    char ocupado;
    int ancho;
    char relleno;
    
    string FormatearCasilla(char letra_asiento, bool esta_ocupado) const {
    	
        char marca = hueco;
        
        if (esta_ocupado) {
            marca = ocupado;
        }

        string contenido = "";
        contenido = contenido + letra_asiento + ":" + marca;

        string resultado = "";
        int num_rellenos = ancho - (int)contenido.size();
        
        for (int i = 0; i < num_rellenos; i++) {
            resultado = resultado + relleno;
        }
        resultado = resultado + contenido;

        return resultado;
    }

public:
    EscritorAvion(Avion & el_avion) 
	: a(el_avion) {
		
        hueco = HUECO_DEF;
        ocupado = OCUPADO_DEF;
        ancho = ANCHO_DEF;
        relleno = RELLENO_DEF;
    }

    EscritorAvion(Avion & el_avion,
                  char el_hueco, char el_ocupado, int el_ancho)
        : a(el_avion) {
        	
        hueco = el_hueco;
        ocupado = el_ocupado;
        
        if (el_ancho > 0) {
            ancho = el_ancho;
        }
        else {
            ancho = ANCHO_DEF;
        }
        relleno = RELLENO_DEF;
    }

    string ToString() const {
    	
        string cad = "";
        cad = cad + "Ocupadas: " + to_string(a.GetNumPlazasOcupadas()) +
              "/" + to_string(a.GetNumMaxPlazasOcupadas()) + "\n";

        int min_f = a.GetMinFila();
        int max_f = a.GetMaxFila();
        char min_a = a.GetMinAsiento();
        int num_asientos = a.GetNumAsientosFila();

        for (int f = min_f; f <= max_f; f++) {
        	
            cad = cad + "Fila " + to_string(f) + ": ";
            
            for (int c = 0; c < num_asientos; c++) {
                char letra = min_a + c;
                bool ocup = a.EstaOcupadoAsiento(f, letra);
                cad = cad + FormatearCasilla(letra, ocup);
            }
            cad = cad + "\n";
        }
        
        return cad;
    }
};

// Funcion Principal

int main() {
	
    Avion avion(3, 4, 1, 'A');
    EscritorAvion escritor(avion, '.', 'X', 6);

    avion.MarcaOcupado(1, 'B');
    avion.MarcaOcupado(2, 'C');

    cout << escritor.ToString() << endl;

    avion.MarcaLibre(1, 'B');
    cout << "Tras liberar 1B:\n" << escritor.ToString() << endl;

    return 0;
}
