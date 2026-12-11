/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN V
//
/*
Ahora se van a aplicar descuentos a las tarifas ya calculadas. Los criterios 
a aplicar son los siguientes:
a) Si el trayecto es mayor de 1000 km, se aplica un descuento del 2 %. 
Si el trayecto está entre 601 y 1000 Km, se aplica un descuento del 1 %.
b)  Si el número de puntos es mayor de 200, se aplica un descuento
del 3 % y si es mayor de 400, se aplica un descuento del 4 %.
*/
/***************************************************************************/

#include <iostream>
using namespace std;

int main()
{
	// Declaracion de variables y constantes
	
	const double TARIFA_BASE = 150.0;
	
	const double INCREMENTO_1 = 0.10;
	const double INCREMENTO_2 = 0.15;
	
	const int NUM_KM_1 = 600;
	const int NUM_KM_2 = 1000;
	
	const double DESCUENTO_KM_1 = 0.01;
	const double DESCUENTO_KM_2 = 0.02;
	
	const int PUNTOS_MINIMOS_1 = 200;
	const int PUNTOS_MINIMOS_2 = 400;
	
	const double DESCUENTO_PUNTOS_1 = 0.03;
	const double DESCUENTO_PUNTOS_2 = 0.04;
	
	const double DESCUENTO_NULO = 0.0;
	
	double kilometros;
	int puntos;
	
	double precio_bruto;
	double porcentaje_descuento_km = DESCUENTO_NULO;
	double porcentaje_descuento_puntos = DESCUENTO_NULO;
	
	double cantidad_descuento_km;
	double cantidad_descuento_puntos;	
	double precio_final;
	
	// Entrada de datos
	
	cout << "Introduzca el numero de kilometros: ";
	cin >> kilometros;
	
	cout << "Introduzca el numero de puntos de su tarjeta de fidelizacion: ";
	cin >> puntos;
	
	// Calculos
	// Primero calculamos el precio bruto
	
	if (kilometros <= NUM_KM_1){
		precio_bruto = TARIFA_BASE;
	}
	else if (kilometros <= NUM_KM_2){
		precio_bruto = TARIFA_BASE + ((kilometros - NUM_KM_1) * INCREMENTO_1);
	}
	else {
		precio_bruto = TARIFA_BASE + ((NUM_KM_2 - NUM_KM_1) * INCREMENTO_1) +
		((kilometros - NUM_KM_2) * INCREMENTO_2);
	}
	
	// Calculamos el porcentaje de descuento por kilometros
	
	if (kilometros > NUM_KM_2){
    	porcentaje_descuento_km = DESCUENTO_KM_2;
    }
    else if (kilometros > NUM_KM_1){
        porcentaje_descuento_km = DESCUENTO_KM_1;
    }
	
	// Calculamos el porcentaje de descuento por puntos
	
	if (puntos > PUNTOS_MINIMOS_2){
        porcentaje_descuento_puntos = DESCUENTO_PUNTOS_2;
    }
    else if (puntos > PUNTOS_MINIMOS_1){
        porcentaje_descuento_puntos = DESCUENTO_PUNTOS_1;
    }
    
    // Calculamos las cantidades descontadas sobre el precio bruto
    
    cantidad_descuento_km = precio_bruto * porcentaje_descuento_km;

    cantidad_descuento_puntos = precio_bruto * porcentaje_descuento_puntos;

    // Calculamos el precio neto

    precio_final = precio_bruto - cantidad_descuento_km - 
	               cantidad_descuento_puntos;
	
	// Salida
	
	cout << "Precio bruto: " << precio_bruto << " euros" << endl;
	
	cout << "Descuento por kilometros: " << porcentaje_descuento_km * 100 
	     << "% (" << cantidad_descuento_km << " euros)" << endl;

    cout << "Descuento por puntos: " << porcentaje_descuento_puntos * 100 
	     << "% (" << cantidad_descuento_puntos << " euros)" << endl;
	
	cout << "Precio final: " << precio_final << " euros" << endl;
	
	return 0;
}
