/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN VII
//
/*
Para que la fecha sea válida: 
	a) la cadena tendrá longitud 11, 
	b) el formato será dd/mmm/aaaa, 
	c) el mes se especifica
con tres caracteres alfabéticos, 
	d) día y año se especifican con dígitos y 
	e) se trata de una fecha real.
*/
/***************************************************************************/

#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// Declaracion de constantes

const int LONGITUD_FECHA = 11;
const int LONGITUD_DIA = 2;
const int LONGITUD_MES = 3;
const int LONGITUD_ANIO = 4;

const int POS_DIA = 0;
const int POS_SEPARADOR1 = 2;
const int POS_MES = 3;
const int POS_SEPARADOR2 = 6;
const int POS_ANIO = 7;

const int MIN_DIA = 1;
const int MAX_DIA = 31;
const int MIN_ANIO = 1901;
const int MAX_ANIO = 2100;

const char SEPARADOR = '/';
const string FIN = "FIN";

// Funcion para convertir una cadena a mayusculas

string Convierte_a_Mayusculas(string cadena) {
	
    for (int i = 0; i < cadena.length(); i++) {
        cadena.at(i) = toupper(cadena.at(i));
    }

    return cadena;
}

// Funcion para comprobar si una cadena tiene solo digitos

bool TieneSoloDigitos(string cadena) {
	
    bool resultado = true;

    for (int i = 0; i < cadena.length(); i++) {
        if (!isdigit(cadena.at(i))) {
            resultado = false;
        }
    }

    return resultado;
}

// Funcion para comprobar si una cadena tiene solo letras

bool TieneSoloCaracteresAlfabeticos(string cadena) {
	
    bool resultado = true;

    for (int i = 0; i < cadena.length(); i++) {
        if (!isalpha(cadena.at(i))) {
            resultado = false;
        }
    }

    return resultado;
}

// Funcion para obtener el numero de mes a partir de su abreviatura

int NumeroMes(string mes) {
	
    int numero = 0;

    mes = Convierte_a_Mayusculas(mes);

    if (mes == "ENE") numero = 1;
    else if (mes == "FEB") numero = 2;
    else if (mes == "MAR") numero = 3;
    else if (mes == "ABR") numero = 4;
    else if (mes == "MAY") numero = 5;
    else if (mes == "JUN") numero = 6;
    else if (mes == "JUL") numero = 7;
    else if (mes == "AGO") numero = 8;
    else if (mes == "SEP") numero = 9;
    else if (mes == "OCT") numero = 10;
    else if (mes == "NOV") numero = 11;
    else if (mes == "DIC") numero = 12;

    return numero;
}

// Funcion para comprobar si un anio es bisiesto

bool EsBisiesto(int anio) {
	
    return ((anio % 4 == 0 && anio % 100 != 0) ||
            (anio % 400 == 0));
}

// Funcion para obtener el numero de dias de un mes

int DiasDelMes(int mes, int anio) {
	
    int dias;

    if (mes == 2) {
        if (EsBisiesto(anio)) {
            dias = 29;
        }
        else {
            dias = 28;
        }
    }
    else if (mes == 4 || mes == 6 ||
             mes == 9 || mes == 11) {
        dias = 30;
    }
    else {
        dias = 31;
    }

    return dias;
}

// Funcion para comprobar si una fecha existe en el calendario

bool EsFechaDeCalendario(int dia, int mes, int anio) {
	
    bool resultado = false;

    if (mes >= 1 && mes <= 12 &&
        anio >= MIN_ANIO && anio <= MAX_ANIO) {

        resultado = (dia >= MIN_DIA &&
                     dia <= DiasDelMes(mes, anio));
    }

    return resultado;
}

// Programa Principal

int main() {
	
    // Declaracion de variables

    string fecha;
    string dia_str;
    string mes_str;
    string anio_str;

    int dia;
    int mes;
    int anio;

    int contador = 0;

    bool long_ok;
    bool separadores_ok;
    bool dia_con_digitos;
    bool anio_con_digitos;
    bool digitos_ok;
    bool mes_con_letras;
    bool mes_ok;
    bool dia_ok;
    bool anio_ok;
    bool rango_ok;
    bool calendario_ok;
    bool fecha_ok;

    // Entrada de datos

    cout << "Introduzca una fecha o FIN: ";
    cin >> fecha;

    // Validacion de la fecha

    while (fecha != FIN) {

        // Inicializacion

        dia = 0;
        mes = 0;
        anio = 0;

        dia_con_digitos = false;
        anio_con_digitos = false;
        digitos_ok = false;
        mes_con_letras = false;
        mes_ok = false;
        dia_ok = false;
        anio_ok = false;
        rango_ok = false;
        calendario_ok = false;

        // Comprobar longitud

        long_ok = (fecha.length() == LONGITUD_FECHA);

        // Comprobar separadores

        separadores_ok = false;

        if (long_ok) {
            separadores_ok =
                fecha.at(POS_SEPARADOR1) == SEPARADOR &&
                fecha.at(POS_SEPARADOR2) == SEPARADOR;
        }

        // Comprobar digitos del dia y del anio y letras del mes

        if (long_ok && separadores_ok) {

            dia_str = fecha.substr(POS_DIA, LONGITUD_DIA);
            mes_str = fecha.substr(POS_MES, LONGITUD_MES);
            anio_str = fecha.substr(POS_ANIO, LONGITUD_ANIO);

            dia_con_digitos = TieneSoloDigitos(dia_str);
            anio_con_digitos = TieneSoloDigitos(anio_str);

            digitos_ok = dia_con_digitos && anio_con_digitos;

            mes_con_letras = TieneSoloCaracteresAlfabeticos(mes_str);

            // Comprobar el mes

            if (mes_con_letras) {
                mes = NumeroMes(mes_str);
                mes_ok = (mes != 0);
            }

            // Convertir dia y anio cuando sean digitos

            if (digitos_ok) {
                dia = stoi(dia_str);
                anio = stoi(anio_str);

                dia_ok = (dia >= MIN_DIA && dia <= MAX_DIA);
                anio_ok = (anio >= MIN_ANIO && anio <= MAX_ANIO);

                rango_ok = dia_ok && anio_ok;
            }

            // Comprobar si la fecha existe en el calendario

            if (digitos_ok && rango_ok && mes_ok) {
                calendario_ok = EsFechaDeCalendario(dia, mes, anio);
            }
        }

        // Resultado final

        fecha_ok = long_ok && separadores_ok &&
                   digitos_ok && mes_con_letras &&
                   mes_ok && rango_ok && calendario_ok;

        // Salida

        if (fecha_ok) {
            cout << "La fecha tiene un formato CORRECTO" << endl;
        }
        else {
            cout << "La fecha tiene un formato INCORRECTO" << endl;

            if (!long_ok) {
                cout << "\tLa longitud es incorrecta" << endl;
            }
            else if (!separadores_ok) {
                cout << "\tEl separador es incorrecto" << endl;
            }
            else {
                if (!dia_con_digitos) {
                    cout << "\tDia con caracter(es) incorrecto(s)"
                         << endl;
                }

                if (!anio_con_digitos) {
                    cout << "\tAnio con caracter(es) incorrecto(s)"
                         << endl;
                }

                if (!mes_con_letras) {
                    cout << "\tEl mes debe contener solo letras"
                         << endl;
                }
                else if (!mes_ok) {
                    cout << "\tMes incorrecto" << endl;
                }

                if (digitos_ok) {
                    if (!dia_ok) {
                        cout << "\tRango de dia incorrecto" << endl;
                    }

                    if (!anio_ok) {
                        cout << "\tRango de anio incorrecto" << endl;
                    }
                }

                if (digitos_ok && rango_ok && mes_ok &&
                    !calendario_ok) {
                    cout << "\tFecha no valida en calendario" << endl;
                }
            }
        }

        cout << endl;

        // Aumentar el contador

        contador++;

        // Leer la siguiente cadena

        cout << "Introduzca una fecha o FIN: ";
        cin >> fecha;
    }

    // Resultado final

    cout << "Total de fechas procesadas: " << contador << endl;

    return 0;
}
