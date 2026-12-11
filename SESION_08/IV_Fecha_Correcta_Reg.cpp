/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN VIII
//
/*
Se trata de
a) usar un struct para definir un tipo de dato adecuado para guardar una fecha,
b) escribir una serie de funciones básicas para su gestión, y finalmente
c) escribir un programa para mostrar la funcionalidad del nuevo tipo de dato.
*/
/***************************************************************************/

#include <iostream>
#include <string>
using namespace std;

// Definimos el tipo de dato TipoFecha para almacenar el dia, mes y anio

struct TipoFecha {
	short dia;
	short mes;
	short anio;
};

// Función para establecer una fecha

TipoFecha EstableceFecha(short el_dia, short el_mes, short el_anio) {
    TipoFecha fecha;

    fecha.dia = el_dia;
    fecha.mes = el_mes;
    fecha.anio = el_anio;

    return fecha;
}

// Funciones para extraer los componentes de una fecha

short ExtraeDia(TipoFecha la_fecha) {
    return la_fecha.dia;
}

short ExtraeMes(TipoFecha la_fecha) {
    return la_fecha.mes;
}

short ExtraeAnio(TipoFecha la_fecha) {
    return la_fecha.anio;
}

// Función para comprobar si una fecha existe en el calendario

bool EsFechaDeCalendario(TipoFecha la_fecha) {
	
    bool valida = true;
    int dias_mes;

    if (la_fecha.anio < 1900 || la_fecha.mes < 1 || la_fecha.mes > 12) {
        valida = false;
    }
    else {
    	
        // Determinamos cuántos días tiene el mes
        
        switch (la_fecha.mes)
        {
            case 1:
            case 3:
            case 5:
            case 7:
            case 8:
            case 10:
            case 12:
                dias_mes = 31;
                break;

            case 4:
            case 6:
            case 9:
            case 11:
                dias_mes = 30;
                break;

            case 2:
                dias_mes = 28;

                // Comprobamos si el año es bisiesto
                
                if (la_fecha.anio % 400 == 0 ||
                    (la_fecha.anio % 4 == 0 && la_fecha.anio % 100 != 0)) {
                    dias_mes = 29;
                }
                break;
        }

        if (la_fecha.dia < 1 || la_fecha.dia > dias_mes) {
            valida = false;
        }
    }

    return valida;
}

// Función para convertir una fecha en texto

string ToString(TipoFecha la_fecha) {
	
    string nombre_mes;
    string resultado;
    string parte;
    int i;

    // Obtenemos el nombre del mes
    switch (la_fecha.mes) { 
    
        case 1: nombre_mes = "Enero"; break;
        case 2: nombre_mes = "Febrero"; break;
        case 3: nombre_mes = "Marzo"; break;
        case 4: nombre_mes = "Abril"; break;
        case 5: nombre_mes = "Mayo"; break;
        case 6: nombre_mes = "Junio"; break;
        case 7: nombre_mes = "Julio"; break;
        case 8: nombre_mes = "Agosto"; break;
        case 9: nombre_mes = "Septiembre"; break;
        case 10: nombre_mes = "Octubre"; break;
        case 11: nombre_mes = "Noviembre"; break;
        case 12: nombre_mes = "Diciembre"; break;
    }

    // Añadimos el día
    
    parte = to_string(la_fecha.dia);

    for (i = 0; i < parte.length(); i++) {
        resultado.push_back(parte.at(i));
    }

    // Añadimos " de "
    
    resultado.push_back(' ');
    resultado.push_back('d');
    resultado.push_back('e');
    resultado.push_back(' ');

    // Añadimos el nombre del mes
    
    for (i = 0; i < nombre_mes.length(); i++) {
        resultado.push_back(nombre_mes.at(i));
    }

    // Añadimos " de "
    
    resultado.push_back(' ');
    resultado.push_back('d');
    resultado.push_back('e');
    resultado.push_back(' ');

    // Añadimos el año
    
    parte = to_string(la_fecha.anio);

    for (i = 0; i < parte.length(); i++) {
        resultado.push_back(parte.at(i));
    }

    return resultado;
}

// Programa Principal

int main() {
	
    TipoFecha fecha;
    short dia, mes, anio;

    cout << "Introduce el dia: ";
    cin >> dia;

    cout << "Introduce el mes: ";
    cin >> mes;

    cout << "Introduce el anio: ";
    cin >> anio;

    fecha = EstableceFecha(dia, mes, anio);

    if (EsFechaDeCalendario(fecha)) {
    	
        cout << "La fecha es correcta." << endl;
        cout << "Fecha: " << ToString(fecha) << endl;

        cout << "Dia: " << ExtraeDia(fecha) << endl;
        cout << "Mes: " << ExtraeMes(fecha) << endl;
        cout << "Anio: " << ExtraeAnio(fecha) << endl;
    }
    else {
    	
        cout << "La fecha no es correcta." << endl;
    }

    return 0;
}
