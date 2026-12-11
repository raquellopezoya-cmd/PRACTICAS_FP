/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN VII
//
/*
Escribir un programa que lea los parámetros de una distribución gaussiana y 
a continuación muestre los valores de:
	a) g(x) con la función escrita en el ejercicio 8,
	b) CDF (x) con la función escrita en el ejercicio 34, y
	c) CDF (x) con la función escrita en el ejercicio 35,
para valores de x comprendidos entre µ - 3s y µ + 3s. Use 0.25 como la 
diferencia entre dos valores consecutivos de x.
*/
/***************************************************************************/

#include <iostream>
#include <cmath>
using namespace std;

const double PI = 3.141592653589793;

const double B0 = 0.2316419;
const double B1 = 0.319381530;
const double B2 = -0.356563782;
const double B3 = 1.781477937;
const double B4 = -1.821255978;
const double B5 = 1.330274429;

double Gaussiana(double x, double mu, double sigma) {
	
    double resultado;

    resultado = (1 / (sigma * sqrt(2 * PI))) *
                exp(-0.5 * pow((x - mu) / sigma, 2));

    return resultado;
}

double CDF34(double x, double mu, double sigma) {
	
    double resultado = 0;
    double paso = 0.001;
    double a = mu - 10 * sigma;
    double b = x;
    double punto;

    if (x <= a) {
        resultado = 0;
    }
    else {
        punto = a;

        while (punto < b) {
            resultado = resultado +
                        (Gaussiana(punto, mu, sigma) +
                         Gaussiana(punto + paso, mu, sigma))
                        * paso / 2;

            punto = punto + paso;
        }
    }

    return resultado;
}

double CDF35(double x, double mu, double sigma) {

    double z;
    double z_abs;
    double t;
    double w;
    double resultado;

    z = (x - mu) / sigma;

    if (z < 0) {
        z_abs = -z;
    }
    else {
        z_abs = z;
    }

    t = 1 / (1 + B0 * z_abs);

    w = 1 - Gaussiana(z_abs, 0, 1) *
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

int main() {
	
    // Declaracion de variables y constantes

    double mu;
    double sigma;
    double x;
    double x_inicial;
    double x_final;
    double g;
    double cdf_34;
    double cdf_35;

    const double INCREMENTO = 0.25;
    const int NUM_DESVIACIONES = 3;

    // Entrada de datos

    cout << "Introduzca la media: ";
    cin >> mu;

    cout << "Introduzca la desviacion tipica: ";
	cin >> sigma;
	
	while (sigma <= 0) {
	    cout << "Error. Introduzca una desviacion tipica positiva: ";
	    cin >> sigma;
	}

    // Calculos

    x_inicial = mu - NUM_DESVIACIONES * sigma;
    x_final = mu + NUM_DESVIACIONES * sigma;

    // Salida y calculos para cada valor de x

    for (x = x_inicial; x <= x_final; x = x + INCREMENTO) {

        g = Gaussiana(x, mu, sigma);

        cdf_34 = CDF34(x, mu, sigma);

        cdf_35 = CDF35(x, mu, sigma);

        cout << "x = " << x
             << " g(x) = " << g
             << " CDF ejercicio 34 = " << cdf_34
             << " CDF ejercicio 35 = " << cdf_35
             << endl;
    }

    return 0;
}
