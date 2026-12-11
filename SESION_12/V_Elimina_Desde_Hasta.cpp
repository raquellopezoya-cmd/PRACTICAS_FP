/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN XII
//
/*
Añadir los métodos EliminaDesde y EliminaHasta para eliminar todos los 
caracteres 
	1) desde una posición dada hasta el final 
	2) desde el principio hasta una
posición dada. En ambos casos la posición dada está incluida.
Finalidad: Modificar un vector. Dificultad Baja.
*/
/***************************************************************************/

#include <iostream>
#include <string>
using namespace std;

class SecuenciaCaracteres {

private:

    static const int TAMANIO = 50; 
    char vector_privado[TAMANIO];

    int total_utilizados;

public:
  
    /***********************************************************************/
    // Constructor sin argumentos

    SecuenciaCaracteres (void) : total_utilizados (0) {}
    
	/***********************************************************************/
    // Constructor con argumento string.
    // "Copia" el contenido del string en la secuencia 
	// Parámetros: cad, el dato string que sirve de modelo para la copia

    SecuenciaCaracteres (string cad) 
    {
     	int long_cad = cad.length();
    
     	int num_caracteres; // Número real de caracteres que se guardarán
     	
		if (long_cad > TAMANIO) num_caracteres = TAMANIO;
		else num_caracteres = long_cad;
		
		for (int pos=0; pos<num_caracteres; pos++) 
			vector_privado[pos] = cad.at(pos);
			
		total_utilizados = num_caracteres;	
	}
	
    /***********************************************************************/
    // Constructor con char e int.
    // Rellena la secuencia con "n" caracteres "c".
	// Parámetros: c, el carácter que se copia repetidamente.
	//             n, el número de veces que se copia "c"
	//
	// POST: total_utilizados = min(TAMANIO, n)

	SecuenciaCaracteres (char c, int n)
	{
		int num_caracteres;

		if (n > TAMANIO) num_caracteres = TAMANIO;
		else num_caracteres = n;
			
		for (int pos=0; pos<num_caracteres; pos++) 
			vector_privado[pos] = c;		

		total_utilizados = num_caracteres;		
	}

    /***********************************************************************/
    // Devuelve el número de casillas ocupadas

    int TotalUtilizados (void) { return (total_utilizados); }

    /***********************************************************************/
    // Devuelve el número de casillas disponibles

    int Capacidad (void) { return (TAMANIO); }

    /***********************************************************************/
    // Añade un elemento ("nuevo") al vector.
    // PRE: total_utilizados < TAMANIO
    // 		La adición se realiza si hay alguna casilla disponible.
    // 		El nuevo elemento se coloca al final del vector.
    // 		Si no hay espacio, no se hace nada.

    void Aniade (char nuevo)
    {
        if (total_utilizados < TAMANIO){
            vector_privado[total_utilizados] = nuevo;
            total_utilizados++;
        }
    }

    /***********************************************************************/
    // Devuelve el elemento de la casilla "indice"
    // PRE: 0 <= indice < total_utilizados

    char Elemento (int indice)
    {
        return (vector_privado[indice]);
    }

    /***********************************************************************/
    // Eliminar el carácter de la posición dada por "indice".
    // Realiza un borrado físico (desplazamiento y sustitución).
    // PRE: 0 <= indice < total_utilizados

    void Elimina (int indice)
    {
        if ((indice >= 0) && (indice < total_utilizados)) {

            int tope = total_utilizados-1; // posic. del último

            for (int i = indice ; i < tope ; i++)
                vector_privado[i] = vector_privado[i+1];

            total_utilizados--;
        }
    }

    /***********************************************************************/
    // Compone un string con todos los caracteres que están
    // almacenados en la secuencia y lo devuelve.

    string ToString()
    {
        string cadena;

        for (int i=0; i<total_utilizados; i++)
            cadena = cadena + vector_privado[i];

        return (cadena);
    }
    
    /***********************************************************************/
    // Elimina todos los caracteres desde la posicion pos hasta el final
    // PRE: 0 <= pos < total_utilizados

	void EliminaDesde(int pos) {
		
		if ((pos >= 0) && (pos < total_utilizados)) {
			total_utilizados = pos;
		}
	}
	
	/***********************************************************************/
	// Elimina todos los caracteres desde el inicio hasta la posicion pos
    // PRE: 0 <= pos < total_utilizados
	
	void EliminaHasta(int pos) {
		
		int num_a_eliminar = pos + 1;
		int nuevos_utilizados = total_utilizados - num_a_eliminar;
		
		for (int i=0; i < nuevos_utilizados; i++) {
			vector_privado[i] = vector_privado[i + num_a_eliminar];
		}
		
		total_utilizados = nuevos_utilizados;
	}

};
