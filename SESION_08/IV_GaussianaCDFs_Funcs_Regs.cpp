/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN VIII
//
/*
Cree el tipo de datos Gaussiana usando un registro y reescriba las funciones 
antes mencionadas en base a este nuevo tipo de dato.

Escriba un programa que:
1.- lea los parámetros que definen una distribución gaussiana (filtrados como 
sea conveniente) y los almacene en una dato de tipo Gaussiana,
2.- muestre los valores de x, g(x) y CDF (x) para valores de x en el intervalo
[µ - 3s, µ + 3s], y
3.- pregunte si desea continuar, y de ser así, volver al paso 1.
*/
/***************************************************************************/

#include <iostream>
#include <cmath>
using namespace std;

// Constantes globales

const double PI = 3.141592653589793;

const double B0 = 0.2316419;
const double B1 = 0.319381530;
const double B2 = -0.356563782;
const double B3 = 1.781477937;
const double B4 = -1.821255978;
const double B5 = 1.330274429;

// Definicion del tipo de dato Gaussiana

struct Gaussiana {
    double mu;
    double sigma;
};

// Funcion para calcular el valor de la gaussiana en x

double ValorGaussiana(double x, Gaussiana distribucion) {

    double resultado;

    resultado = (1 / (distribucion.sigma * sqrt(2 * PI))) *
                exp(-0.5 * pow((x - distribucion.mu) / distribucion.sigma, 2));

    return resultado;
}

// Funcion para calcular la CDF mediante integracion numerica

double CDF34(double x, Gaussiana distribucion) {

    double resultado = 0;
    double paso = 0.001;
    double a = distribucion.mu - 10 * distribucion.sigma;
    double b = x;
    double punto;

    if (x <= a) {
        resultado = 0;
    }
    else {
        punto = a;

        while (punto < b) {
            resultado = resultado +
                        (ValorGaussiana(punto, distribucion) +
                         ValorGaussiana(punto + paso, distribucion))
                        * paso / 2;

            punto = punto + paso;
        }
    }

    return resultado;
}

// Funcion para calcular la CDF mediante una aproximacion

double CDF35(double x, Gaussiana distribucion) {

    double z;
    double z_abs;
    double t;
    double w;
    double resultado;

    Gaussiana normal;

    normal.mu = 0;
    normal.sigma = 1;

    z = (x - distribucion.mu) / distribucion.sigma;

    if (z < 0) {
        z_abs = -z;
    }
    else {
        z_abs = z;
    }

    t = 1 / (1 + B0 * z_abs);

    w = 1 - ValorGaussiana(z_abs, normal) *
        (B1 * t + B2 * pow(t, 2) + B3 * pow(t, 3)
        + B4 * pow(t, 4) + B5 * pow(t, 5));

    if (z >= 0) {
        resultado = w;
    }
    else {
        resultado = 1 - w;
    }

    return resultado;
}

// Programa principal

int main() {

    // Declaracion de variables y constantes

    Gaussiana distribucion;

    double x;
    double x_inicial;
    double x_final;
    double g;
    double cdf_34;
    double cdf_35;

    char continuar;

    const double INCREMENTO = 0.25;
    const int NUM_DESVIACIONES = 3;

    // Lectura de los parametros de la distribucion

    do {

        cout << "Introduzca la media: ";
        cin >> distribucion.mu;

        cout << "Introduzca la desviacion tipica: ";
        cin >> distribucion.sigma;

        while (distribucion.sigma <= 0) {
            cout << "Error. Introduzca una desviacion tipica positiva: ";
            cin >> distribucion.sigma;
        }

        // Calculo de los extremos del intervalo

        x_inicial = distribucion.mu - NUM_DESVIACIONES * distribucion.sigma;
        x_final = distribucion.mu + NUM_DESVIACIONES * distribucion.sigma;

        // Calculo y salida de los valores

        for (x = x_inicial; x <= x_final; x = x + INCREMENTO) {

            g = ValorGaussiana(x, distribucion);

            cdf_34 = CDF34(x, distribucion);

            cdf_35 = CDF35(x, distribucion);

            cout << "x = " << x
                 << " g(x) = " << g
                 << " CDF ejercicio 34 = " << cdf_34
                 << " CDF ejercicio 35 = " << cdf_35
                 << endl;
        }

        // Preguntar si desea continuar

        cout << endl;
        cout << "Desea introducir otra distribucion? (s/n): ";
        cin >> continuar;

    } while (continuar == 's' || continuar == 'S');

    return 0;
}
