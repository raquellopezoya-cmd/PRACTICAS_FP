/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN V
//
/*
Realizar un programa que realice la conversión entre dos unidades de distancia 
del SI. Las unidades contempladas serán: mm (milímetros), cm (centímetros), m 
(metros) y km (kilómetros).
*/
/***************************************************************************/

#include <iostream>
#include <string>
using namespace std;

int main()
{
	// Declaracion de variables y constantes
	
	const double MM_A_MM = 1.0;
	const double CM_A_MM = 10.0;
	const double M_A_MM = 1000.0;
	const double KM_A_MM = 1000000.0;
	
	const string SEPARADOR = "a";
	
	double valor;
    string unidad_inicial;
    string separador;
    string unidad_final;

    double factor_inicial = 0;
    double factor_final = 0;
    double valor_mm;
    double resultado;

    bool datos_correctos = true;
    
    // Entrada de datos
    
    cout << "> ";
    
    if (!(cin >> valor >> unidad_inicial >> separador >> unidad_final)) {
		datos_correctos = false;
		cout << "Error: datos de entrada incorrectos." << endl;
	}
	
	// Calculos
	
	if (datos_correctos) {
		if (separador != SEPARADOR || valor < 0) {
			
			datos_correctos = false;
			cout << "Error: separador o valor incorrecto." << endl;
		}
	}
	
	// Comprobamos las unidades
	
	if (datos_correctos) {
        bool unidad_inicial_correcta = unidad_inicial == "mm" ||
             unidad_inicial == "cm" || unidad_inicial == "m" ||
             unidad_inicial == "km";

        bool unidad_final_correcta = unidad_final == "mm" ||
             unidad_final == "cm" || unidad_final == "m" || 
			 unidad_final == "km";

        if (!unidad_inicial_correcta || !unidad_final_correcta) {
            datos_correctos = false;
            cout << "Error: unidad desconocida." << endl;
        }
    }
    
    // Calculamos los factores y el resultado
    
    if (datos_correctos)
    {
        if (unidad_inicial == "mm")
            factor_inicial = MM_A_MM;
        else if (unidad_inicial == "cm")
            factor_inicial = CM_A_MM;
        else if (unidad_inicial == "m")
            factor_inicial = M_A_MM;
        else
            factor_inicial = KM_A_MM;

        if (unidad_final == "mm")
            factor_final = MM_A_MM;
        else if (unidad_final == "cm")
            factor_final = CM_A_MM;
        else if (unidad_final == "m")
            factor_final = M_A_MM;
        else
            factor_final = KM_A_MM;

        valor_mm = valor * factor_inicial;
        resultado = valor_mm / factor_final;
    }
	
	// Salidas
	
	if (datos_correctos) {
		cout << valor << " " << unidad_inicial << " = " << resultado 
		     << " " << unidad_final << endl;
	}
		
	return 0;
}
