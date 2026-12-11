/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN XII
//
/*
Escriba las clases Punto2D y SecuenciaPunto2D. Escriba una aplicación que sea
capaz de leer un número indeterminado de puntos, que se guardarán en una 
secuencia de datos Punto2D. La lectura finalizará introduciendo FIN cuando se 
solicite la coordenada x de un punto.
Después de la lectura, mostrará la colección completa y la distancia total entre 
todas las parejas de puntos consecutivos.
*/
/***************************************************************************/

#include <iostream>
#include <string>
#include <cmath>
using namespace std;

class Punto2D {
private:
    double x;
    double y;

public:
    // Constructor sin argumentos 
    
    Punto2D() : x(0.0), y(0.0) {}

    // Constructor con coordenadas x e y
    
    Punto2D(double abscisa, double ordenada) : x(abscisa), y(ordenada) {}

    // Metodos modificadores 
    
    void SetX(double nueva_x) {
        x = nueva_x;
    }

    void SetY(double nueva_y) {
        y = nueva_y;
    }

    // Metodos consultores 
    
    double GetX() const {
        return x;
    }

    double GetY() const {
        return y;
    }

    // Distancia entre este punto y otro
    
    double DistanciaA(const Punto2D & otro) const {
        double dx = x - otro.x;
        double dy = y - otro.y;
        return sqrt(dx * dx + dy * dy);
    }

    // Comprueba si dos puntos tienen las mismas coordenadas
    
    bool EsIgual(const Punto2D & otro) const {
        return (x == otro.x) && (y == otro.y);
    }

    // Representación textual del punto
    
    string ToString() const {
        return "(" + to_string(x) + ", " + to_string(y) + ")";
    }
};

class SecuenciaPunto2D {
private:
    static const int TAMANIO = 50;
    Punto2D vector_privado[TAMANIO];
    int total_utilizados;

public:
    // Constructor sin argumentos
    
    SecuenciaPunto2D() : total_utilizados(0) {}

    // Devuelve el número de casillas ocupadas
    
    int TotalUtilizados() const {
        return total_utilizados;
    }

    // Devuelve la capacidad máxima del vector
    
    int Capacidad() const {
        return TAMANIO;
    }

    // Añade un punto al final si hay espacio
    
    void Aniade(const Punto2D & nuevo) {
    	
        if (total_utilizados < TAMANIO) {
            vector_privado[total_utilizados] = nuevo;
            total_utilizados++;
        }
    }

    // Devuelve el punto en la posición indicada
    // PRE: 0 <= indice < total_utilizados
    
    Punto2D Elemento(int indice) const {
        return vector_privado[indice];
    }

    // Devuelve un string con todos los puntos de la secuencia
    
    string ToString() const {
    	
        string cad;
        
        for (int i = 0; i < total_utilizados; i++) {
            cad += vector_privado[i].ToString();
            if (i < total_utilizados - 1) {
                cad += " - ";
            }
        }
        return cad;
    }
};

int main() {
	
    SecuenciaPunto2D secuencia;
    string entrada_x;

    cout << "Introduzca puntos (escriba FIN en la coordenada x para terminar):" 
	     << endl;

    cout << "Coordenada x: ";
    cin >> entrada_x;

    while ((entrada_x != "FIN") && 
	       (secuencia.TotalUtilizados() < secuencia.Capacidad())) {
	       	
        double x = stod(entrada_x);
        double y;

        cout << "Coordenada y: ";
        cin >> y;

        secuencia.Aniade(Punto2D(x, y));

        cout << "Coordenada x: ";
        cin >> entrada_x;
    }

    cout << "\nColeccion de puntos (" << secuencia.TotalUtilizados() 
	     << "):" << endl;
	     
    cout << secuencia.ToString() << endl;

    double distancia_total = 0.0;
    
    for (int i = 0; i < secuencia.TotalUtilizados() - 1; i++) {
        distancia_total += 
		secuencia.Elemento(i).DistanciaA(secuencia.Elemento(i + 1));
    }

    cout << "Distancia total entre parejas consecutivas: " 
	     << distancia_total << endl;

    return 0;
}
