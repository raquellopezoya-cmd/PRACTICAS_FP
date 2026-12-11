/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN V
//
/*
Reescribir la solución del ejercicio 44 de la Relación de Problemas I 
añadiendo instrucciones condicionales sobre la fecha leida para evitar 
realizar cálculos sobre datos incorrectos.
Ahora deberá comprobar la validez de la fecha considerado los días que 
tiene cada mes y el caso excepcional de Febrero en años bisiestos.
*/
/***************************************************************************/

#include <iostream>
#include <string>
#include <cctype>
using namespace std;

int main()
{
    // Declaracion de constantes
    
    const int LONGITUD_FECHA = 11;

    const int POS_DIA = 0;
    const int LONGITUD_DIA = 2;

    const int POS_SEPARADOR1 = 2;
    const int POS_MES = 3;
    const int LONGITUD_MES = 3;

    const int POS_SEPARADOR2 = 6;
    const int POS_ANIO = 7;
    const int LONGITUD_ANIO = 4;

    const int DIA_MINIMO = 1;
    const int DIA_MAXIMO = 31;

    const string ANIO_MINIMO = "1901";
    const string ANIO_MAXIMO = "2100";

    // Entrada de datos
    
    string fecha;

    cout << "Introduzca una fecha: ";
    cin >> fecha;

    // Calculos
    // Empezamos suponiendo que la fecha es incorrecta
    
    bool fecha_correcta = false;
    
	// Comprobamos longitud
    
    bool longitud_correcta = fecha.length() == LONGITUD_FECHA;
    
    if (longitud_correcta){
    	
    	// Comprobamos separadores
    
    	bool separadores_correctos = fecha.at(POS_SEPARADOR1) == '/' &&
                                     fecha.at(POS_SEPARADOR2) == '/';
        
        if (separadores_correctos){
        	
        	// Comprobamos que el dia y el año tienen digitos
        	
        	bool dia_numerico =
                isdigit(fecha.at(POS_DIA)) &&
                isdigit(fecha.at(POS_DIA + 1));

            bool anio_numerico =
                isdigit(fecha.at(POS_ANIO)) &&
                isdigit(fecha.at(POS_ANIO + 1)) &&
                isdigit(fecha.at(POS_ANIO + 2)) &&
                isdigit(fecha.at(POS_ANIO + 3));
                
            if (dia_numerico && anio_numerico){
        	
	        	// Extraemos y comprobamos el anio
	    
	    		string anio_str = fecha.substr(POS_ANIO, LONGITUD_ANIO);
	
	    		bool anio_correcto = anio_str >= ANIO_MINIMO &&
	                                 anio_str <= ANIO_MAXIMO;
	            
	            if (anio_correcto){
	            	
	            	// Comprobamos si el anio es bisiesto
	    
	    			int anio = stoi(anio_str);
	    
	    			bool es_bisiesto = ((anio%4 == 0 && anio%100 != 0) 
					                     || (anio%400 == 0));
		
					// Extraemos el mes
	    
				    string mes = fecha.substr(POS_MES, LONGITUD_MES);
				
				    mes.at(0) = toupper(mes.at(0));
				    mes.at(1) = toupper(mes.at(1));
				    mes.at(2) = toupper(mes.at(2));
	
				    // Comprobamos el mes
				    
				    bool mes_correcto = mes == "ENE" ||
				                        mes == "FEB" ||
				                        mes == "MAR" ||
				                        mes == "ABR" ||
				                        mes == "MAY" ||
				                        mes == "JUN" ||
				                        mes == "JUL" ||
				                        mes == "AGO" ||
				                        mes == "SEP" ||
				                        mes == "OCT" ||
				                        mes == "NOV" ||
				                        mes == "DIC";
				    
				    if (mes_correcto){
				    	
				    	// Calculamos el maximo de dias del mes
				    	
				    	int dia_maximo = DIA_MAXIMO;
				    	
				    	if (mes == "ABR" || mes == "JUN" || 
						    mes == "SEP" || mes == "NOV")
	    					dia_maximo = 30;
	    	
	    				else if (mes == "FEB"){
	    					if (es_bisiesto)
	    						dia_maximo = 29;
	    					else 
	    						dia_maximo = 28;
	    				}
			    
						// Extraemos y comprobamos el dia
	    
	    				string dia_str = fecha.substr(POS_DIA, LONGITUD_DIA);
	    				int dia = stoi(dia_str);
	
					    bool dia_correcto = dia >= DIA_MINIMO &&
					                        dia <= dia_maximo;
	
	    				// Comprobamos la fecha completa
	    
	    				fecha_correcta = dia_correcto;
					}
				}
			}
		}
	}
	// Salida
    
    cout << "Fecha correcta: " << fecha_correcta << endl;

    return 0;
}
