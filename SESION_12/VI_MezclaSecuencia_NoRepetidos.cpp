/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN XII
//
/*
Añada a la clase SecuenciaEnteros el método:
	SecuenciaEnteros Mezcla_NoRepetidos (SecuenciaEnteros otra)
que realiza la mezcla de la secuencia implícita con otra pero sin valores 
repetidos. 
El método devuelve una nueva secuencia, y no modifica ninguna de las que 
intervienen en la mezcla.
Implemente la mezcla en sentido creciente.
Dificultad Media.
*/
/***************************************************************************/

#include <iostream>
#include <string>
using namespace std;

class SecuenciaEnteros {
private:
    static const int TAMANIO = 100;
    int vector_privado[TAMANIO];
    int total_utilizados;

public:
    // Constructor sin argumentos
    
    SecuenciaEnteros() {
        total_utilizados = 0;
    }

    // Devuelve el número de casillas ocupadas
    
    int TotalUtilizados() const {
        return total_utilizados;
    }

    // Devuelve la capacidad máxima del vector
    
    int Capacidad() const {
        return TAMANIO;
    }

    // Añade un elemento al final si hay espacio
    
    void Aniade(int nuevo) {
        if (total_utilizados < TAMANIO) {
            vector_privado[total_utilizados] = nuevo;
            total_utilizados++;
        }
    }

    // Devuelve el elemento de la casilla "indice"
    // PRE: 0 <= indice < total_utilizados
    
    int Elemento(int indice) const {
        return vector_privado[indice];
    }

    // Comprueba si la secuencia está ordenada en sentido creciente
    
    bool EstaOrdenadaCreciente() const {
        bool ordenada = true;

        for (int i = 1; i < total_utilizados && ordenada; i++) {
            if (vector_privado[i] < vector_privado[i - 1]) {
                ordenada = false;
            }
        }

        return ordenada;
    }

    // Mezcla ordenada en sentido creciente sin modificar ni la secuencia
    // implicita ni otra
    
    SecuenciaEnteros Mezcla(SecuenciaEnteros otra) const {
        SecuenciaEnteros mezclada;
        int i = 0;
        int j = 0;

        while (i < total_utilizados && j < otra.total_utilizados &&
               mezclada.TotalUtilizados() < mezclada.Capacidad()) {
            if (vector_privado[i] <= otra.vector_privado[j]) {
                mezclada.Aniade(vector_privado[i]);
                i++;
            }
            else {
                mezclada.Aniade(otra.vector_privado[j]);
                j++;
            }
        }

        while (i < total_utilizados &&
               mezclada.TotalUtilizados() < mezclada.Capacidad()) {
            mezclada.Aniade(vector_privado[i]);
            i++;
        }

        while (j < otra.total_utilizados &&
               mezclada.TotalUtilizados() < mezclada.Capacidad()) {
            mezclada.Aniade(otra.vector_privado[j]);
            j++;
        }

        return mezclada;
    }

    // Mezcla en sentido creciente sin valores repetidos.
    // Si alguna de las secuencias no está ordenada en sentido creciente,
    // devuelve una secuencia vacía.
    // No modifica ni la secuencia implicita ni otra.
    
    SecuenciaEnteros Mezcla_NoRepetidos(SecuenciaEnteros otra) const {
        SecuenciaEnteros resultado;

        if (EstaOrdenadaCreciente() && otra.EstaOrdenadaCreciente()) {
            SecuenciaEnteros ordenada = Mezcla(otra);
            int n = ordenada.TotalUtilizados();

            for (int i = 0; i < n; i++) {
                int actual = ordenada.Elemento(i);
                int tam_res = resultado.TotalUtilizados();

                if (tam_res == 0 || resultado.Elemento(tam_res - 1) != actual) {
                    resultado.Aniade(actual);
                }
            }
        }

        return resultado;
    }

    // Compone un string con los elementos de la secuencia
    
    string ToString() const {
        string cad = "{";

        for (int i = 0; i < total_utilizados; i++) {
            cad = cad + to_string(vector_privado[i]);
            if (i < total_utilizados - 1) {
                cad = cad + ", ";
            }
        }

        cad = cad + "}";
        return cad;
    }
};

int main() {
	
    SecuenciaEnteros s1;
    s1.Aniade(1);
    s1.Aniade(3);
    s1.Aniade(3);
    s1.Aniade(7);
    s1.Aniade(10);

    SecuenciaEnteros s2;
    s2.Aniade(2);
    s2.Aniade(3);
    s2.Aniade(5);
    s2.Aniade(7);
    s2.Aniade(12);

    SecuenciaEnteros mezcla_sin_rep = s1.Mezcla_NoRepetidos(s2);

    cout << "s1: " << s1.ToString() << endl;
    cout << "s2: " << s2.ToString() << endl;
    cout << "Mezcla_NoRepetidos(s1, s2): " << mezcla_sin_rep.ToString() << endl;

    SecuenciaEnteros desordenada;
    desordenada.Aniade(5);
    desordenada.Aniade(2);
    desordenada.Aniade(8);

    SecuenciaEnteros vacia = s1.Mezcla_NoRepetidos(desordenada);
    cout << "Con secuencia desordenada: " << vacia.ToString()
         << " (elementos: " << vacia.TotalUtilizados() << ")" << endl;

    return 0;
}
