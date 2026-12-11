/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN VIII
//
/*
Queremos una solución más compacta y modular, de tal forma que podamos disponer
de una función única para:
a) Indicar si la fecha es correcta o no (función bool), y
b) Proporcionar el mensaje de error.

El mensaje de error se calcula al mismo tiempo que se procesa la fecha y se 
establece a través de una referencia a una variable de la función llamadora 
para que al finalizar la ejecución de la función de validación dispongamos 
del mensaje de error adecuado.

La función de validación tendrá el prototipo:
	bool ValidaFecha_1 (string fecha, string & mensaje);

La función main quedará ahora mucho más simple:
	string mensaje; // Mensaje de error asociado al resultado.
	bool fecha_ok = ValidaFecha_1 (fecha, mensaje);
Finalidad: Familiarizarnos con el paso por referencia. Dificultad Media.
*/
/***************************************************************************/

#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// Constantes Globales

const int MIN_DIA = 1;
const int MAX_DIA = 31;
const int MIN_MES = 1;
const int MAX_MES = 12;
const int MIN_ANIO = 1901;
const int MAX_ANIO = 2100;

// Prototipos de funciones

string EliminaUltimosSeparadores(string cadena);
string EliminaPrimerosSeparadores(string cadena);
string EliminaSeparadoresExtremos(string cadena);

bool TieneSoloDigitos(string cadena);
string Convierte_a_Mayusculas(string cadena);

bool EsMesCorrecto(string cadena);
int NumeroDeMes(string cadena);

bool EsMesTreintaDias(int el_mes);
bool EsMesTreintayunDias(int el_mes);
bool EsFebrero(int el_mes);

bool EsBisiesto(int el_anio);
bool EsFechaDeCalendario(int el_dia, int el_mes, int el_anio);

bool ValidaFecha_1(string fecha, string & mensaje);


// Programa Principal

int main()
{
    const string TERMINADOR = "FIN";

    int contador_fechas_leidas = 0;

    string fecha;
    string mensaje;

    cout << endl;
    cout << "...................................................." << endl;
    cout << endl;

    getline(cin, fecha);

    fecha = EliminaSeparadoresExtremos(fecha);

    while (fecha != TERMINADOR) {
    	
        cout << "Fecha procesada: |" << fecha << "|" << endl;
        cout << endl;

        contador_fechas_leidas++;

        // Validacion de la fecha y calculo del mensaje

        bool fecha_ok = ValidaFecha_1(fecha, mensaje);

        // Salida

        if (fecha_ok) {
        	
            cout << "La fecha tiene un formato CORRECTO" << endl;
        }
        else {
        	
            cout << "La fecha tiene un formato INCORRECTO" << endl;
            cout << mensaje;
        }

        cout << endl;

        // Nueva lectura

        cout << endl;
        cout << "...................................................." << endl;
        cout << endl;

        getline(cin, fecha);

        fecha = EliminaSeparadoresExtremos(fecha);
    }

    cout << endl;
    cout << "RESUMEN" << endl;
    cout << endl;
    cout << "Fechas leidas: " << contador_fechas_leidas << endl;

    return 0;
}


// Funcion para eliminar los separadores del final

string EliminaUltimosSeparadores(string cadena) { 

    while (cadena.length() > 0 && cadena.at(cadena.length() - 1) == ' ') {
        cadena = cadena.substr(0, cadena.length() - 1);
    }

    return cadena;
}


// Funcion para eliminar los separadores del principio

string EliminaPrimerosSeparadores(string cadena) {
	
    while (cadena.length() > 0 && cadena.at(0) == ' ') {
    	
        cadena = cadena.substr(1, cadena.length() - 1);
    }

    return cadena;
}


// FUncion para eliminar los separadores de ambos extremos

string EliminaSeparadoresExtremos(string cadena) {
	
    return EliminaPrimerosSeparadores( EliminaUltimosSeparadores(cadena) );
}


// Funcion para comprobar si una cadena tiene solo digitos 

bool TieneSoloDigitos(string cadena) {
	
    bool correcto = true;
    int i = 0;

    if (cadena.length() == 0) {
        correcto = false;
    }

    while (i < cadena.length() && correcto) {
    	
        if (!isdigit(cadena.at(i))) {
        	
            correcto = false;
        }

        i++;
    }

    return correcto;
}


// Funcion para convertir una cadena a mayusculas

string Convierte_a_Mayusculas(string cadena) {

    for (int i = 0; i < cadena.length(); i++) {
    	
        cadena.at(i) = toupper(cadena.at(i));
    }

    return cadena;
}


// Funcion para comprobar si el mes es correcto

bool EsMesCorrecto(string cadena) {
	
    bool correcto = false;

    cadena = Convierte_a_Mayusculas(cadena);

    if (cadena == "ENE" || cadena == "FEB" ||
        cadena == "MAR" || cadena == "ABR" ||
        cadena == "MAY" || cadena == "JUN" ||
        cadena == "JUL" || cadena == "AGO" ||
        cadena == "SEP" || cadena == "OCT" ||
        cadena == "NOV" || cadena == "DIC")
    {
        correcto = true;
    }

    return correcto;
}


// Funcion para obtener el numero del mes

int NumeroDeMes(string cadena) {
	
    int mes = 0;

    cadena = Convierte_a_Mayusculas(cadena);

    if (cadena == "ENE")
        mes = 1;
    else if (cadena == "FEB")
        mes = 2;
    else if (cadena == "MAR")
        mes = 3;
    else if (cadena == "ABR")
        mes = 4;
    else if (cadena == "MAY")
        mes = 5;
    else if (cadena == "JUN")
        mes = 6;
    else if (cadena == "JUL")
        mes = 7;
    else if (cadena == "AGO")
        mes = 8;
    else if (cadena == "SEP")
        mes = 9;
    else if (cadena == "OCT")
        mes = 10;
    else if (cadena == "NOV")
        mes = 11;
    else if (cadena == "DIC")
        mes = 12;

    return mes;
}


// Funcion para comprobar si el mes tiene 30 dias

bool EsMesTreintaDias(int el_mes) {
	
    return (el_mes == 4 || el_mes == 6 || el_mes == 9 || el_mes == 11);
}


// Funcion para comprobar si el mes tiene 31 dias

bool EsMesTreintayunDias(int el_mes) {
	
    return (el_mes == 1 || el_mes == 3 || el_mes == 5 || el_mes == 7 ||
            el_mes == 8 || el_mes == 10 || el_mes == 12);
}


// Funcion para comprobar si el mes es febrero

bool EsFebrero(int el_mes) {
	
    return (el_mes == 2);
}


// Funcion para comprobar si el año es bisiesto

bool EsBisiesto(int el_anio) {
	
    return (el_anio % 400 == 0 || (el_anio % 4 == 0 && el_anio % 100 != 0));
}


// FUncion para comprobar si la fecha existe en el calendario

bool EsFechaDeCalendario(int el_dia, int el_mes, int el_anio) {
	
    bool correcta = false;
    int dias_mes = 0;

    if (EsMesTreintaDias(el_mes)) {
        dias_mes = 30;
    }
    
    else if (EsMesTreintayunDias(el_mes)) {
        dias_mes = 31;
    }
    
    else if (EsFebrero(el_mes)) {
    	
        dias_mes = 28;

        if (EsBisiesto(el_anio)) {
            dias_mes = 29;
        }
    }

    if (el_dia >= MIN_DIA && el_dia <= dias_mes) {
        correcta = true;
    }

    return correcta;
}


// Funcion para validar la fecha y mensaje de error

bool ValidaFecha_1(string fecha, string & mensaje) {

    const char SEPARADOR1 = '/';
    const char SEPARADOR2 = SEPARADOR1;

    const int LONG_OK = 11;

    const int LONG_DIA = 2;
    const int LONG_MES = 3;
    const int LONG_ANIO = 4;

    const int INIC_DIA = 0;
    const int POS_SEPARADOR1 = INIC_DIA + LONG_DIA;
    const int INIC_MES = POS_SEPARADOR1 + 1;
    const int POS_SEPARADOR2 = INIC_MES + LONG_MES;
    const int INIC_ANIO = POS_SEPARADOR2 + 1;

    bool long_ok = false;

    bool separadores_ok = false;
    bool separador1_ok = false;
    bool separador2_ok = false;

    bool digitos_dia_y_anio_ok = false;
    bool dia_con_digitos = false;
    bool anio_con_digitos = false;

    bool rango_dia_y_anio_ok = false;
    bool dia_ok = false;
    bool mes_ok = false;
    bool anio_ok = false;

    bool calendario_ok = false;

    bool fecha_ok;

    // Limpiar el mensaje

    mensaje.clear();

    // Comprobar longitud

    long_ok = (fecha.length() == LONG_OK);

    if (long_ok) {
    	
        // Comprobar separadores

        separador1_ok = (fecha.at(POS_SEPARADOR1) == SEPARADOR1);
        separador2_ok = (fecha.at(POS_SEPARADOR2) == SEPARADOR2);

        separadores_ok = separador1_ok && separador2_ok;

        if (separadores_ok) {
        	
            // Comprobar digitos del dia y anio

            string dia_str = fecha.substr(INIC_DIA, LONG_DIA);
            string anio_str = fecha.substr(INIC_ANIO, LONG_ANIO);

            dia_con_digitos = TieneSoloDigitos(dia_str);
            anio_con_digitos = TieneSoloDigitos(anio_str);

            digitos_dia_y_anio_ok = dia_con_digitos && anio_con_digitos;

            if (digitos_dia_y_anio_ok) {
            	
                // Comprobar rangos

                int dia, mes, anio;

                dia = stoi(dia_str);
                anio = stoi(anio_str);

                dia_ok = (dia >= MIN_DIA && dia <= MAX_DIA);
                anio_ok = (anio >= MIN_ANIO && anio <= MAX_ANIO);

                rango_dia_y_anio_ok = dia_ok && anio_ok;

                if (rango_dia_y_anio_ok) {
                	
                    // Comprobar el mes

                    string mes_str = fecha.substr(INIC_MES, LONG_MES);

                    mes_ok = EsMesCorrecto(mes_str);

                    if (mes_ok) {
                        mes = NumeroDeMes(mes_str);

                        // Comprobar el calendario

                        calendario_ok = EsFechaDeCalendario(dia, mes, anio);
                    }
                }
            }
        }
    }

    // Resultado final

    fecha_ok = long_ok && separadores_ok &&
               digitos_dia_y_anio_ok &&
               rango_dia_y_anio_ok &&
               mes_ok && calendario_ok;

    // Calcular el mensaje de error

    if (!fecha_ok) {
    	
        if (!long_ok) {
        	
            mensaje += "\tLa longitud es incorrecta\n";
        }
        
        else if (!separadores_ok) {
            mensaje += "\tSeparador(es) incorrecto(s)\n";

            if (!separador1_ok)
                mensaje += "\tSeparador 1 incorrecto\n";

            if (!separador2_ok)
                mensaje += "\tSeparador 2 incorrecto\n";
        }
        
        else if (!digitos_dia_y_anio_ok) {
            mensaje += "\tDia/anio con caracter(es) incorrecto(s)\n";

            if (!dia_con_digitos)
                mensaje += "\tDia con caracter(es) incorrecto(s)\n";

            if (!anio_con_digitos)
                mensaje += "\tAnio con caracter(es) incorrecto(s)\n";
        }
        
        else if (!rango_dia_y_anio_ok) {
            mensaje += "\tRango de dia y/o anio incorrecto(s)\n";

            if (!dia_ok)
                mensaje += "\tRango de dia incorrecto\n";

            if (!anio_ok)
                mensaje += "\tRango de anio incorrecto\n";
        }
        
        else if (!mes_ok) {
            mensaje += "\tMes incorrecto\n";
        }
        
        else if (!calendario_ok) {
            mensaje += "\tFecha no valida en calendario\n";
        }
    }

    return fecha_ok;
}
