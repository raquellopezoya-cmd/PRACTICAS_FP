/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN XIII
//
/*
El ejercicio a resolver consiste en calcular el rectángulo envolvente que 
contiene a todos los puntos que conforman una nube de puntos. Deberá decidir 
si el problema se resuelve en la función main, con una función externa o con 
un método de una clase. Justifique su elección.
El programa deberá montar una nube de puntos (objeto NubePuntos) leyendo su
contenido. La lectura finaliza cuando se encuentra el punto (0, 0). Calculará 
el rectángulo envolvente y mostrarlo.
*/
/***************************************************************************/

#include <iostream>
using namespace std;

// Clase Punto2D

class Punto2D {
private:
    double x;
    double y;

public:
    Punto2D() : x(0.0), y(0.0) {}

    Punto2D(double absc, double ord) : x(absc), y(ord) {}

    double Abscisa() {
        return x;
    }

    double Ordenada() {
        return y;
    }

    void SetCoordenadas(double absc, double ord) {
        x = absc;
        y = ord;
    }
};

// Clase Rectangulo

class Rectangulo {
private:
    Punto2D esq_sup_izda;
    Punto2D esq_inf_dcha;

public:
    Rectangulo(Punto2D la_esq_sup_izda, Punto2D la_esq_inf_dcha)
        : esq_sup_izda(la_esq_sup_izda), esq_inf_dcha(la_esq_inf_dcha) {}

    Punto2D EsqSupIzda() {
        return esq_sup_izda;
    }

    Punto2D EsqInfDcha() {
        return esq_inf_dcha;
    }

    void SetEsqSupIzda(Punto2D la_esq_sup_izda) {
        esq_sup_izda = la_esq_sup_izda;
    }

    void SetEsqInfDcha(Punto2D la_esq_inf_dcha) {
        esq_inf_dcha = la_esq_inf_dcha;
    }
};

// Clase NubePuntos

class NubePuntos {
private:
    static const int MAX = 100;
    Punto2D v[MAX];
    int util;

public:
    NubePuntos() : util(0) {}

    int Capacidad() {
        return MAX;
    }

    int Utilizados() {
        return util;
    }

    void Aniade(Punto2D pto) {
        if (util < MAX) {
            v[util] = pto;
            util++;
        }
    }

    Punto2D Elemento(int indice) {
        return v[indice];
    }

    // Método para calcular el rectángulo envolvente
    
    Rectangulo RectanguloEnvolvente() {
        double min_x = v[0].Abscisa();
        double max_x = v[0].Abscisa();
        double min_y = v[0].Ordenada();
        double max_y = v[0].Ordenada();

        for (int i = 1; i < util; i++) {
            double absc = v[i].Abscisa();
            double ord = v[i].Ordenada();

            if (absc < min_x) {
                min_x = absc;
            }
            if (absc > max_x) {
                max_x = absc;
            }
            if (ord < min_y) {
                min_y = ord;
            }
            if (ord > max_y) {
                max_y = ord;
            }
        }

        Punto2D sup_izda(min_x, max_y);
        Punto2D inf_dcha(max_x, min_y);

        return Rectangulo(sup_izda, inf_dcha);
    }
};

// Funcion Principal

int main() {
	
    NubePuntos nube;
    double x, y;
    bool terminar = false;

    cout << "Introduzca puntos (x y). Finalice con (0 0):" << endl;

    while (!terminar && nube.Utilizados() < nube.Capacidad()) {
        cin >> x >> y;

        if (x == 0.0 && y == 0.0) {
            terminar = true;
        }
        else {
            Punto2D pto(x, y);
            nube.Aniade(pto);
        }
    }

    if (nube.Utilizados() > 0) {
        Rectangulo envolvente = nube.RectanguloEnvolvente();
        Punto2D sup_izda = envolvente.EsqSupIzda();
        Punto2D inf_dcha = envolvente.EsqInfDcha();

        cout << endl;
        cout << "Rectangulo envolvente:" << endl;
        cout << "Esquina superior izquierda: ("
             << sup_izda.Abscisa() << ", " << sup_izda.Ordenada() << ")"<< endl;
        cout << "Esquina inferior derecha:  ("
             << inf_dcha.Abscisa() << ", " << inf_dcha.Ordenada() << ")"<< endl;
    }
    else {
        cout << endl << "No se introdujeron puntos en la nube." << endl;
    }

    return 0;
}
