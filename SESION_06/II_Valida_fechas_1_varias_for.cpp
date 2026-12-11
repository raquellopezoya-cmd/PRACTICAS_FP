/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN VI
//
/*
Cada programa deberá indicar, para cada cadena leída, su validez o los 
problemas detectados. Finalmente indicará cuántas fechas ha procesado. 
Cada iteración del programa deberá procesar una cadena. La diferencia 
básica entre los cuatro programas será el tipo de ciclo que se va a utilizar:
	3.- Controlar la repetición mediante un ciclo for.
Lo primero que lee este programa es el número de fechas que va a procesar (ver
ejemplo C). El número indicado de fechas puede ser diferente al de la cantidad
de fechas/líneas que siguen en el fichero.
*/
/***************************************************************************/

#include <iostream>
#include <string>
#include <cctype>
using namespace std;

int main()
{
	// Declaracion de variable y constantes
	
	const char SEPARADOR1 = '/';	
	const char SEPARADOR2 = SEPARADOR1;	
	
	const int  LONG_OK = 11; 

	const int  LONG_DIA  = 2;	
	const int  LONG_MES  = 3;
	const int  LONG_ANIO = 4;
	
	const int  INIC_DIA  = 0;
	const int  POS_SEPARADOR1 = INIC_DIA+LONG_DIA;
	const int  INIC_MES  = POS_SEPARADOR1+1;	
	const int  POS_SEPARADOR2 = INIC_MES+LONG_MES;
	const int  INIC_ANIO = POS_SEPARADOR2+1;
	
	const int MIN_DIA  = 1;
	const int MAX_DIA  = 31;
	const int MIN_ANIO = 1901;
	const int MAX_ANIO = 2100;
	
	const string FIN = "FIN";
						
	string fecha;
	int contador = 0;
	int numero_fechas;
	
	// Entrada de datos
	
	cout << "Introduzca el numero de fechas a procesar: ";
	cin >> numero_fechas;
	
	cout << "Introduzca una fecha o FIN: ";
	cin >> fecha;
	
	// Claculos
	// Repetimos mientras la cadena no es fin	

	for (int i=0; i < numero_fechas; i++){
		
		// Inicializamos las valiables de validacion
		
		bool fecha_ok = false;
		bool long_ok = false; 
		bool separadores_ok = false; 
		bool digitos_dia_y_anio_ok = false; 
		bool rango_dia_y_anio_ok = false; 
		bool mes_ok = false; 
		
		bool dia_con_digitos  = false; 
		bool anio_con_digitos = false; 	
		bool dia_ok  = false;
		bool anio_ok = false;
		bool calendario_ok = false; 
		
		bool es_enero = false;
        bool es_febrero = false;
        bool es_marzo = false;
        bool es_abril = false;
        bool es_mayo = false;
        bool es_junio = false;
        bool es_julio = false;
        bool es_agosto = false;
        bool es_septiembre = false;
        bool es_octubre = false;
        bool es_noviembre = false;
        bool es_diciembre = false;

        int dia = 0;
        int anio = 0;
	
		// 1. Comprobar longitud
		
		long_ok = (fecha.length() == LONG_OK);
		
		if (long_ok) { 
					
			// 2. Comprobar separador.
			// Solo se comprueba si la longitud es correcta.
		
			bool separador1_ok = (fecha.at(POS_SEPARADOR1) == SEPARADOR1);
			bool separador2_ok = (fecha.at(POS_SEPARADOR2) == SEPARADOR2);
			separadores_ok = separador1_ok && separador2_ok;
		
			if (separadores_ok) { // long_ok && separador_ok	
		
				// 3. Comprobar si las subcadenas que deben recoger el día y 
				//    el año contiene únicamente dígitos. 
			
				string dia_str  = fecha.substr(INIC_DIA,  LONG_DIA);
				string anio_str = fecha.substr(INIC_ANIO, LONG_ANIO);
				     
				dia_con_digitos  = isdigit(dia_str.at(0)) && 
				                   isdigit(dia_str.at(1)); 
				anio_con_digitos = isdigit(anio_str.at(0)) && 
				                   isdigit(anio_str.at(1)) &&
								   isdigit(anio_str.at(2)) && 
				                   isdigit(anio_str.at(3)); 
			
				digitos_dia_y_anio_ok = dia_con_digitos && anio_con_digitos;
				
		
				if (digitos_dia_y_anio_ok) { 
											 
					// 4. Comprobar si los números (dia y anio) están en rango.  
		
					dia  = stoi(dia_str);
					anio = stoi(anio_str);
					
					// MUY IMPORTANTE: Podemos convertir con stoi porque estamos 
					// seguros de que la transformación no fallará porque 
					// digitos_ok == true
					
					dia_ok  = (dia  >= MIN_DIA  && dia  <= MAX_DIA);
					anio_ok = (anio >= MIN_ANIO && anio <= MAX_ANIO);
				
					rango_dia_y_anio_ok = dia_ok && anio_ok;
					 
					if (rango_dia_y_anio_ok) { 
												 
						// 5. Comprobar si el mes es correcto.   
										
						string mes_str = fecha.substr(INIC_MES,LONG_MES);
						
						// Pasar a mayúsculas para reducir el comparaciones.  
						
						string mes_str_may = mes_str;
						mes_str_may.at(0) = toupper(mes_str.at(0)); 
						mes_str_may.at(1) = toupper(mes_str.at(1)); 
						mes_str_may.at(2) = toupper(mes_str.at(2));
	
						bool es_enero      = (mes_str_may == "ENE");
						bool es_febrero    = (mes_str_may == "FEB");
						bool es_marzo      = (mes_str_may == "MAR");
						bool es_abril      = (mes_str_may == "ABR");
						bool es_mayo       = (mes_str_may == "MAY");
						bool es_junio      = (mes_str_may == "JUN");
						bool es_julio      = (mes_str_may == "JUL");
						bool es_agosto     = (mes_str_may == "AGO");
						bool es_septiembre = (mes_str_may == "SEP");
						bool es_octubre    = (mes_str_may == "OCT");
						bool es_noviembre  = (mes_str_may == "NOV");
						bool es_diciembre  = (mes_str_may == "DIC");
						
					mes_ok = es_enero || es_febrero || es_marzo || es_abril || 
					         es_mayo || es_junio || es_julio || es_agosto || 
							 es_septiembre || es_octubre || es_noviembre || 
							 es_diciembre;
	
			
						if (mes_ok) { 
	
							// 6. Comprobar si la fecha existe en el calendario.   
						
							if (es_febrero) { // Mes de 28 ó 29 días
							
								bool es_bisiesto = (((anio % 4 == 0) && 
							            (anio%100 != 0)) || (anio%400 == 0));	
								
							if (es_bisiesto) calendario_ok = (dia <= MAX_DIA-2);
							  else calendario_ok = (dia <= MAX_DIA-3);
							}
							
							else { // Meses de 30 ó 31 días
								
								// Meses de 30 días
								if (es_abril || es_junio || 
							         es_septiembre || es_noviembre)
							         
									calendario_ok = (dia <= MAX_DIA-1);	
	
								// El resto de meses tienen 31 días y ya están 
								// verificados previamente 
								else calendario_ok = true;
							}
	
						} // if (mes_ok) 
	
					} // if (rango_dia_y_anio_ok) 
	
				} // if (digitos_dia_y_anio_ok)
				
			} // if (separadores_ok)
		
		} // if (long_ok)
		
		
		// 7. Resultado final 
		
		fecha_ok = long_ok && separadores_ok  && digitos_dia_y_anio_ok 
		                   && rango_dia_y_anio_ok && mes_ok && calendario_ok;           
	                  							 		 
		// Salida
				
		if (fecha_ok) {
			cout << "La fecha tiene un formato CORRECTO" << endl; 
		}
		else {
			
			cout << "La fecha tiene un formato INCORRECTO" << endl; 
			
			if (!long_ok) 
			
				cout << "\tLa longitud es incorrecta" << endl;  
				
			else if (!separadores_ok)
			
				cout << "\tEl separador es incorrecto" << endl;  
			
			else if (!digitos_dia_y_anio_ok) {
				
				cout << "\tDia y/o anio con caracter(es) incorrecto(s)" << endl;  
		
				// Los dos errores son posibles --> if consecutivos
				
				if (!dia_con_digitos) 
					cout << "\tDia con caracter(es) incorrecto(s)" << endl;  
				if (!anio_con_digitos) 
					cout << "\tAnio con caracter(es) incorrecto(s)" << endl;  
			}
			
			else if (!rango_dia_y_anio_ok) {
	
				cout << "\tRango de dia y/o anio incorrecto(s)" << endl;  
		 
		 		// Los dos errores son posibles --> if consecutivos
	
				if (!dia_ok) 
					cout << "\tRango de dia incorrecto" << endl;  
				if (!anio_ok) 
					cout << "\tRango de anio incorrecto" << endl;  		
			}
		
			else if (!mes_ok) 
					
				cout << "\tMes incorrecto" << endl;  
				
			else if (!calendario_ok) 
				
				cout << "\tFecha no valida en calendario";
		}
		
		cout << endl; 
	
		// Aumentamos el contador
		
		contador++;
		
		// Leemos la sigueinte cadena solo si quedan fechas por procesar
		
		if (i < numero_fechas - 1) {
			cout << "Introduzca una fecha o FIN: ";
		    cin >> fecha;    
		}
    
	}
	
	cout << "Total de fechas procesadas: " << contador << endl;
	
	return 0;
}
