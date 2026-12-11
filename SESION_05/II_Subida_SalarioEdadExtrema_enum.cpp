/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN V
//
/*
Cread un programa que lea el valor de la edad (entero), el salario (real) y 
la categoría laboral (entero) de una persona y actualice el salario si se 
cumple alguna condición.
Se subirá el salario un 2 % si es mayor de 65 o menor de 35 años. Si también 
tiene un salario inferior a 1000 euros, se le subirá otro 5 %, y si es mayor
o igual que 1000 euros pero inferior a 1500 euros se le subirá el 3.5 %.
*/
/***************************************************************************/

#include <iostream>
using namespace std;

enum class Categoria {
	Direccion = 1, 
	Coordinador = 2, 
	Jefe = 3, 
	Operario = 4, 
	Base = 5
	
};

int main()
{
	// Declaracion de constantes
	
	const double PORCENTAJE_EDAD = 0.02;
	const double PORCENTAJE_SALARIO_1 = 0.05;
	const double PORCENTAJE_SALARIO_2 = 0.035;
	
	const double PORCENTAJE_CAT12 = 0.005;
	const double PORCENTAJE_CAT3 = 0.01;
	const double PORCENTAJE_CAT45 = 0.015;
	
	const int EDAD_MINIMA = 16;
    const int EDAD_SUBIDA_MINIMA = 35;
    const int EDAD_SUBIDA_MAXIMA = 65;

    const double SALARIO_MINIMO = 1000.0;
    const double SALARIO_MAXIMO = 1500.0;

    const int CATEGORIA_MINIMA = 1;
    const int CATEGORIA_MAXIMA = 5;
	
	// Declaracion de variables
	
	int categoria_leida;
	int edad;
	double salario;
	double salario_inicial;
	
	Categoria categoria_laboral = Categoria::Base;
	
	bool edad_correcta = false;
	bool salario_correcto = false; 
	bool categoria_correcta = false;
	bool datos_correctos;
	
	double porcentaje_edad = 0.0;
    double porcentaje_salario = 0.0;
    double porcentaje_categoria = 0.0;

    double subida_edad = 0.0;
    double subida_salario = 0.0;
    double subida_categoria = 0.0;

    double salario_edad = 0.0;
    double salario_salario = 0.0;
    double salario_final = 0.0;
    double subida_total;
	
	// Entrada de datos
	
	cout << "Introduzca su categoria laboral: ";
	cin >> categoria_leida;
	
	cout << "Introduzca su edad: "; 
	cin >> edad;
	
	cout << "Introduzca su salario: ";
	cin >> salario;
	
	// Calculos
	// Primero comprobaremos que los datos sean correctos
	
	edad_correcta = edad >= EDAD_MINIMA;
	
    salario_correcto = salario > 0;

    categoria_correcta = categoria_leida >= CATEGORIA_MINIMA &&
                         categoria_leida <= CATEGORIA_MAXIMA;

    datos_correctos = edad_correcta && salario_correcto && categoria_correcta;

    if (datos_correctos) {
        
		// Convertimos el entero a la categoria enumerada

        switch (categoria_leida) {
            case 1:
                categoria_laboral = Categoria::Direccion;
                break;
            case 2:
                categoria_laboral = Categoria::Coordinador;
                break;
            case 3:
                categoria_laboral = Categoria::Jefe;
                break;
            case 4:
                categoria_laboral = Categoria::Operario;
                break;
            case 5:
                categoria_laboral = Categoria::Base;
                break;
        }

        // Guardamos el salario inicial

        salario_inicial = salario;

        // Subida segun la edad

        if (edad < EDAD_SUBIDA_MINIMA || edad > EDAD_SUBIDA_MAXIMA) {        	
            porcentaje_edad = PORCENTAJE_EDAD;
            subida_edad = salario * porcentaje_edad;
            salario = salario + subida_edad;

            // Subida segun el salario

            if (salario < SALARIO_MINIMO) {
                porcentaje_salario = PORCENTAJE_SALARIO_1;
            }
            
            else if (salario < SALARIO_MAXIMO) {
                porcentaje_salario = PORCENTAJE_SALARIO_2;
            }
            
            subida_salario = salario * porcentaje_salario;
            salario = salario + subida_salario;
        }

        salario_edad = salario;

        // Subida por categoria laboral

        switch (categoria_laboral)
        {
            case Categoria::Direccion:
                porcentaje_categoria = 0.0;
                break;

            case Categoria::Coordinador:
                porcentaje_categoria = 0.0;
                break;

            case Categoria::Jefe:
                porcentaje_categoria = 0.0;
                break;

            case Categoria::Operario:
                porcentaje_categoria = PORCENTAJE_CAT45;
                break;

            case Categoria::Base:
                porcentaje_categoria = PORCENTAJE_CAT45;
                break;
        }

        subida_categoria = salario * porcentaje_categoria;
        salario = salario + subida_categoria;

        salario_final = salario;
        subida_total = salario_final - salario_inicial;

        // Salidas

        if (porcentaje_edad > 0) {
            cout << "Edad (" << porcentaje_edad * 100
                 << "% sobre " << salario_inicial << " E) = "
                 << subida_edad << " E --> "
                 << salario_inicial + subida_edad << " E" << endl;
        }

        if (porcentaje_salario > 0) {
            cout << "Salario (" << porcentaje_salario * 100
                 << "% sobre " << salario_edad - subida_salario
                 << " E) = " << subida_salario
                 << " E --> " << salario_edad << " E" << endl;
        }

        if (porcentaje_categoria > 0) {
            cout << "Categoria (" << porcentaje_categoria * 100
                 << "% sobre " << salario_edad << " E) = "
                 << subida_categoria << " E --> "
                 << salario_final << " E" << endl;
        }

        cout << "--------" << endl;
        cout << "Subida total --------> "
             << subida_total << " E" << endl;
        cout << "Salario Final: " << salario_final << endl;
    }
    else {
        cout << "Error: los datos introducidos no son validos."
             << endl;
    }
	
	return 0;	
}
