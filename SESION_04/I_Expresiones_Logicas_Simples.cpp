/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN IV
//
/*	
Escriba en un único programa la solución a los siguientes casos, que requieren 
expresiones lógicas para su resolución. Use variables lógicas para guardar el 
resultado de la evaluación. Los nombres de estas variables deben ser claros y 
adecuados para el problema que se resuelve.
*/
/***************************************************************************/

#include <iostream>
#include <cctype>
using namespace std;

int main()
{
	// Declaracion de variables
	
	char letra;
    int edad;
    int anio;
    double distancia;
    const double LIMITE = 100.0;
    int numero1, numero2;

    // Vamos haciendo cada apartado por separado

    // a) Letra mayúscula
    
    cout << "a) Introduzca una letra: ";
    cin >> letra;

    bool es_mayuscula = letra >= 'A' && letra <= 'Z';

    cout << "Es mayuscula: " << es_mayuscula << endl;


    // b) Edad entre 18 y 67
    
    cout << "b) Introduzca una edad: ";
    cin >> edad;

    bool edad_valida = edad >= 18 && edad < 67;

    cout << "Edad valida: " << edad_valida << endl;


    // c) Año bisiesto
    
    cout << "c) Introduzca un año: ";
    cin >> anio;

    bool es_bisiesto = (anio % 4 == 0 && anio % 100 != 0) ||
                       (anio % 400 == 0);

    cout << "Es bisiesto: " << es_bisiesto << endl;


    // d) Distancia menor que LIMITE
    
    cout << "d) Introduzca una distancia: ";
    cin >> distancia;

    bool distancia_valida = distancia < LIMITE;

    cout << "Distancia menor que LIMITE: " << distancia_valida << endl;


    // e) Comparar dos números
    
    cout << "e) Introduzca dos numeros: ";
    cin >> numero1 >> numero2;

    bool es_menor = numero1 < numero2;
    bool es_igual = numero1 == numero2;
    bool es_mayor = numero1 > numero2;

    cout << "Es menor: " << es_menor << endl;
    cout << "Es igual: " << es_igual << endl;
    cout << "Es mayor: " << es_mayor << endl;

    return 0;
	
}
