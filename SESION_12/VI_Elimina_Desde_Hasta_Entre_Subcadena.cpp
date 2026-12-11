/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN XII
//
/*
Reescribir los métodos escritos en los ejercicios 58 y 59 de manera que los 
métodos indicados en esos ejercicios devuelvan una nueva secuencia, dejando 
la secuencia implícita sin modificar.
Amplía la función main y practique con objetos anónimos.
Finalidad: Trabajar con métodos que devuelven un objeto de la misma clase. 
Practicar con objetos anónimos. Dificultad Media.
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

    int TotalUtilizados (void) const { return (total_utilizados); }

    /***********************************************************************/
    // Devuelve el número de casillas disponibles

    int Capacidad (void) const { return (TAMANIO); }

    /***********************************************************************/
    // Añade un elemento ("nuevo") al vector.
    // PRE: total_utilizados < TAMANIO
    //      La adición se realiza si hay alguna casilla disponible.
    //      El nuevo elemento se coloca al final del vector.
    //      Si no hay espacio, no se hace nada.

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

    char Elemento (int indice) const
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

    string ToString() const
    {
        string cadena;

        for (int i=0; i<total_utilizados; i++)
            cadena = cadena + vector_privado[i];

        return (cadena);
    }
    
    /***********************************************************************/
    // Devuelve una nueva secuencia eliminando los caracteres desde la
    // posición pos hasta el final. No modifica el objeto.
    // PRE: 0 <= pos < total_utilizados

    SecuenciaCaracteres EliminaDesde(int pos) const
    {
        SecuenciaCaracteres nueva;

        if ((pos >= 0) && (pos < total_utilizados)) {
            for (int i = 0; i < pos; i++) {
                nueva.Aniade(vector_privado[i]);
            }
        }

        return nueva;
    }
    
    /***********************************************************************/
    // Devuelve una nueva secuencia eliminando los caracteres desde el inicio
    // hasta la posición pos. No modifica el objeto.
    // PRE: 0 <= pos < total_utilizados
    
    SecuenciaCaracteres EliminaHasta(int pos) const
    {
        SecuenciaCaracteres nueva;

        if ((pos >= 0) && (pos < total_utilizados)) {
            for (int i = pos + 1; i < total_utilizados; i++) {
                nueva.Aniade(vector_privado[i]);
            }
        }

        return nueva;
    }
    
    /***********************************************************************/
    // Devuelve una nueva secuencia eliminando los caracteres entre
    // pos_inicial y pos_final. No modifica el objeto.
    // PRE: 0 <= pos_inicial < pos_final < total_utilizados
    
    SecuenciaCaracteres EliminaEntre (int pos_inicial, int pos_final) const
    {
        SecuenciaCaracteres nueva;

        if ((pos_inicial >= 0) && (pos_inicial < pos_final) &&
            (pos_final < total_utilizados)) {

            for (int i = 0; i < pos_inicial; i++) {
                nueva.Aniade(vector_privado[i]);
            }

            for (int i = pos_final + 1; i < total_utilizados; i++) {
                nueva.Aniade(vector_privado[i]);
            }
        }

        return nueva;
    }

    /***********************************************************************/
    // Devuelve una nueva secuencia con únicamente los caracteres entre
    // pos_inicial y pos_final. No modifica el objeto.
    // PRE: 0 <= pos_inicial < pos_final < total_utilizados
    
    SecuenciaCaracteres Subcadena (int pos_inicial, int pos_final) const
    {
        SecuenciaCaracteres nueva;

        if ((pos_inicial >= 0) && (pos_inicial < pos_final) &&
            (pos_final < total_utilizados)) {

            for (int i = pos_inicial; i <= pos_final; i++) {
                nueva.Aniade(vector_privado[i]);
            }
        }

        return nueva;
    }

};

int main()
{
    SecuenciaCaracteres original("* Hola  *");

    cout << "Original: [" << original.ToString() << "]" << endl;

    // Uso con objetos con nombre
    
    SecuenciaCaracteres s1 = original.EliminaDesde(6);
    cout << "EliminaDesde(6): [" << s1.ToString() << "]" << endl;

    SecuenciaCaracteres s2 = s1.EliminaHasta(1);
    cout << "EliminaHasta(1) sobre s1: [" << s2.ToString() << "]" << endl;

    SecuenciaCaracteres s3 = original.EliminaEntre(2, 5);
    cout << "EliminaEntre(2, 5): [" << s3.ToString() << "]" << endl;

    SecuenciaCaracteres s4 = original.Subcadena(2, 5);
    cout << "Subcadena(2, 5): [" << s4.ToString() << "]" << endl;

    cout << "Original tras todas las llamadas: [" << original.ToString() << "]";

    return 0;
}
