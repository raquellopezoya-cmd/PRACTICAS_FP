/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN XI
//
/*
Debe ampliar la clase introduciendo los constructores que estime oportuno. 
Tenga en cuenta que la función matemática gaussiana viene determinada 
unívocamente por el valor de la esperanza y la desviación, es decir, estos 
dos parámetros distinguen a una función gaussiana de otra.
Como aplicación calcule y muestre los valores de g(x) y CF D(x) (las dos 
versiones) para valores x ? [µ - 3 s, µ + 3 s] con ?x = 0,5 .
Finalidad: Familiarizarnos con la definición de clases. Dificultad Baja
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

// Creamos la clase Gaussiana

class Gaussiana {
private:
	double mu;
	double sigma;

public: 

	// Constructor
	
	Gaussiana(double media, double desviacion){
		mu = media;
		sigma = desviacion;
	}
	
	// Metodos de acceso
	
	double GetMu() {
		return mu;
	}
	
	double GetSigma() {
		return sigma;
	}
	
	// Metodos para calcular la gaussiana
	
	double Valor(double x) {
		
		double resultado;

    	resultado = (1 / (sigma * sqrt(2 * PI))) *
                exp(-0.5 * pow((x - mu) / sigma, 2));

    	return resultado;
	}
	
	double CDF34(double x) {
		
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
	                        (Valor(punto) + 
							 Valor(punto + paso))
	                        * paso / 2;
	
	            punto = punto + paso;
	        }
	    }
	    return resultado;
	}
	
	double CDF35(double x) {
		
		double z;
	    double z_abs;
	    double t;
	    double w;
	    double resultado;
	
	    Gaussiana normal(0, 1);
	
	    z = (x - mu) / sigma;
	
	    if (z < 0) {
	        z_abs = -z;
	    }
	    else {
	        z_abs = z;
	    }
	
	    t = 1 / (1 + B0 * z_abs);
	
	    w = 1 - normal.Valor(z_abs) *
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
	
	// Metodo para obtener la representacion textual
	
	string ToString() {
		return "N (" + to_string(mu) + ", " + to_string(sigma) + ")";
	}
};

// Programa principal

int main() {

    // Declaracion de variables y constantes

    double desviacion;
    double media;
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
        cin >> media;

        cout << "Introduzca la desviacion tipica: ";
        cin >> desviacion;

        while (desviacion <= 0) {
            cout << "Error. Introduzca una desviacion tipica positiva: ";
            cin >> desviacion;
        }
        
        // Creamos el objeto de la clase
        
        Gaussiana distribucion(media, desviacion);

        // Calculo de los extremos del intervalo

        x_inicial = distribucion.GetMu() - 
				    NUM_DESVIACIONES * distribucion.GetSigma();
        x_final = distribucion.GetMu() + 
				  NUM_DESVIACIONES * distribucion.GetSigma();

        // Calculo y salida de los valores

        for (x = x_inicial; x <= x_final; x = x + INCREMENTO) {

            g = distribucion.Valor(x);

            cdf_34 = distribucion.CDF34(x);

            cdf_35 = distribucion.CDF35(x);

            cout << "x = " << x
                 << " g(x) = " << g
                 << " CDF34 = " << cdf_34
                 << " CDF35 = " << cdf_35
                 << endl;
        }

        // Preguntar si desea continuar

        cout << endl;
        cout << "Desea introducir otra distribucion? (s/n): ";
        cin >> continuar;

    } while (continuar == 's' || continuar == 'S');

    return 0;
}
